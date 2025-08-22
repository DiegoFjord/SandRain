#include "editBlocks.h"
#include "camera.h"
#include "helperFuncs.h"
#include "selectDetails.h"
#include "inventory.h"

#include <iostream>

void runMineAndPlace(float currentFrame, float& mineTick, Camera camera) {
    if(gameVars::rmKey) {
        mineblock(gameVars::chunkarray, gameVars::inventory, camera, gameVars::modifiedBlocks);
    }

    if(gameVars::lmKey) {
        if(currentFrame - mineTick > 0.0625) {
            mineTick = currentFrame;
            placeblock(gameVars::chunkarray, gameVars::inventory, gameVars::modifiedBlocks,camera, gameVars::inventoryPlace);
        }
    }

}


void lowerAboveBlocks(blockObj iblock, std::vector<blockObj>& blockVec) {
    float lastTop = 0;
    float deltaDrop;

    lastTop = iblock.coors.y;
    lastTop += 0.5 * iblock.quantity;
    for(int i = 0; i < blockVec.size(); i++) {
        // exit early if done
        if(blockVec[i].coors.x > iblock.coors.x && blockVec[i].coors.z > iblock.coors.z) {
            break;
        }
        if(isSameXZ(blockVec[i].coors, iblock.coors)) {
            if(blockVec[i].coors.y > iblock.coors.y) {
                if(blockVec[i].blockType < 0) {
                    break;
                }
                deltaDrop = blockVec[i].coors.y - (0.5 *blockVec[i].quantity);
                deltaDrop -= lastTop;
                blockVec[i].coors.y -= deltaDrop;
                lastTop = blockVec[i].coors.y + (0.5 *blockVec[i].quantity);
            }
        }
    }
}


bool addBlockSides(blockObj iBlock,std::vector<blockObj>& blockVec, chunkObj* chunkarray[]) {
    int index = -1;
    iBlock.quantity = 0.125;
    // check to see if index is a valid place to build
    for(int i = 0; i < blockVec.size(); i++) {
        if(isSameXZ(iBlock.coors, blockVec[i].coors)) {
            if(blockVec[i].coors.y + (0.5 * blockVec[i].quantity) < iBlock.coors.y) {
                index = i;
                continue;
            }
            if(blockVec[i].coors.y - (0.5 * blockVec[i].quantity) < iBlock.coors.y) {
                if(iBlock.blockType == blockVec[i].blockType) {
                    index = i;
                    continue;
                }
                return false;
            }
        }
    }
    // add the block if there is no block above it in the blockVec
    if(index != -1) {
        //only build if space
        if(isSpaceAbove(blockVec, index)) {
            if(iBlock.blockType == blockVec[index].blockType) {
                increaseBlock(blockVec[index]);
            } else {
                iBlock.coors = blockVec[index].coors;
                iBlock.coors.y += 0.5 * blockVec[index].quantity;
                iBlock.coors.y += 0.5 * 0.125;
                if(index == blockVec.size() - 1) {
                    blockVec.push_back(iBlock);
                } else {
                    blockVec.insert(blockVec.begin() + index + 1, iBlock);
                }
                return true;
            }
            return false;
        } else {
            return false;
        }
    }
    // check the land vec and add it there if possible

    std::pair<int, int> coordinates = grabLandIndex(chunkarray[0]->renderArr[0].coors, iBlock.coors);
    if(coordinates.first > 8 || coordinates.first < 0 || coordinates.second < 0 || coordinates.second > 255) {
        return false;
    }
    blockObj& curBlock = chunkarray[coordinates.first]->renderArr[coordinates.second];
    if(curBlock.coors.y + (0.5 * curBlock.quantity) > iBlock.coors.y) {
        if(curBlock.blockType != 1) {
            return false;
        }
    }
    if(iBlock.blockType == curBlock.blockType) {
        increaseBlock(curBlock);
    } else {
        iBlock.coors.y = curBlock.coors.y;
        iBlock.coors.y += 0.5 * curBlock.quantity;
        iBlock.coors.y += 0.5 * 0.125;
        addBlock(iBlock, curBlock,blockVec);
        return true;
    }

    return false;
}


// addBlock(type of block, where to place block above, modList)
void addBlock(blockObj inventoryBlock, blockObj curBlock, std::vector<blockObj>& modifiedBlocks) {
    blockObj insertblock;
    insertblock.blockType = inventoryBlock.blockType;
    insertblock.quantity = 0.125;
    insertblock.coors = curBlock.coors;
    insertblock.coors.y += abs(0.5 * curBlock.quantity);
    insertblock.coors.y += 0.5 * 0.125;
    addToModList(modifiedBlocks, insertblock);
}

void increaseBlock(blockObj& iBlock) {
    iBlock.quantity += 0.125;
    iBlock.coors.y += 0.5 * 0.125;
}

void placeblock(chunkObj* chunkarray[], blockObj inventory[], std::vector<blockObj>& modifiedBlocks, Camera camera, int inventoryPlace) {
    //use the closest one
    selectDetails closest;
    int a = -1;
    int b = 0;
    int c = 0;

    // check and remove the block from inventory
    if(!updateInventory(inventory, inventoryPlace)) {
        return;
    }

    findClosestBlock(chunkarray, inventory, camera, modifiedBlocks, a, b, c, closest);

    if(modifiedBlocks.size() > 10000) {
        std::cout<<"USING LOTS OF BLOCKS";
        return;
    }

    if(a == -1 && !closest.isSelected) {
        return;
    }

    blockObj invBlock = inventory[inventoryPlace];
    blockObj jBlock; // temporary variable
    jBlock.quantity = 0.125;
    std::pair<int, int> xyFaceSum = getXYAdd(closest.face);

    //if there is a block above return
    if(closest.isSelected) {
        if(isBlockAbove(modifiedBlocks[c],modifiedBlocks)) {
            // add to the sides
            setUpTopBlock(jBlock, modifiedBlocks[c],xyFaceSum, invBlock.blockType, 0.125);
            addBlockSides(jBlock, modifiedBlocks, chunkarray);
            return;
        }
    } else {
        if(isBlockAbove(chunkarray[a]->renderArr[b], modifiedBlocks)) {
            // add to the sides
            setUpTopBlock(jBlock, chunkarray[a]->renderArr[b],  xyFaceSum, invBlock.blockType, 0.125);
            addBlockSides(jBlock, modifiedBlocks, chunkarray);
            return;
        }
    }

    float addAmount = 0.125;

    // NOTE: curBlock is the block selected by the mouse
    if(!closest.isSelected) {
        blockObj& curBlock = chunkarray[a]->renderArr[b];
        if(curBlock.blockType == invBlock.blockType ) {
            increaseBlock(curBlock);
        }
        if(curBlock.blockType != invBlock.blockType ) {
            if(closest.face == 4) {
                addBlock(invBlock, curBlock, modifiedBlocks);
            } else {
                setUpTopBlock(jBlock, curBlock,  xyFaceSum, invBlock.blockType, 0.125);
                addBlockSides(jBlock, modifiedBlocks, chunkarray);
                return;
            }
        }
    }
    if(closest.isSelected) {
        if(modifiedBlocks[c].blockType == invBlock.blockType ) {
            increaseBlock(modifiedBlocks[c]);
        }
        if (modifiedBlocks[c].blockType != invBlock.blockType ) {
            if(closest.face == 4) {
                setUpTopBlock(jBlock, modifiedBlocks[c], {0,0}, invBlock.blockType, 0.125);
                jBlock.coors.y += 0.5 * 0.125;
                if(c == modifiedBlocks.size() - 1) {
                    modifiedBlocks.push_back(jBlock);
                } else {
                    modifiedBlocks.insert(modifiedBlocks.begin() + c + 1, jBlock);
                }
            } else {
                // add to the sides
                setUpTopBlock(jBlock, modifiedBlocks[c], xyFaceSum, invBlock.blockType, 0.125);
                addBlockSides(jBlock, modifiedBlocks, chunkarray);
                return;
            }
        }
    }
// grab the face its on and add the block
}

void addToModList(std::vector<blockObj>& modifiedBlocks, blockObj insertBlock) {
    if(modifiedBlocks.size() < 1) {
        modifiedBlocks.push_back(insertBlock);
        return;
    }
    if(GreaterBlock(insertBlock, modifiedBlocks.back())) {
        modifiedBlocks.push_back(insertBlock);
        return;
    }
    // add to top of block for now (do this in the modified block array
    for(int i = 0; i < modifiedBlocks.size(); i++) {
        if(GreaterBlock(modifiedBlocks[i], insertBlock)) {
            modifiedBlocks.insert(modifiedBlocks.begin() + i, insertBlock);
            return;
        }
    }
}


void rain(std::vector<blockObj>& modifiedBlocks, chunkObj *chunkArray[], bool tick) {
    if(!tick) {
        return;
    }
    for(int i = 1; i < modifiedBlocks.size(); i++) {
        if(modifiedBlocks[i - 1].coors.x != modifiedBlocks[i].coors.x) {
            if(modifiedBlocks[i - 1].coors.z != modifiedBlocks[i].coors.z) {
                if((float)rand()/RAND_MAX > 0.8) {
                    if(modifiedBlocks[i - 1].blockType > 0) {
                        increaseBlock(modifiedBlocks[i - 1]);
                    }
                }
            }
        }
    }

    for(int i = 0; i < 9; i++) {
        bool rainBlock = true;
        int modIndex = 0;

        for(int j = 0; j < chunkArray[i]->renderArr.size(); j++) {
            blockObj& tempBlock= chunkArray[i]->renderArr[j];

            while(modIndex < modifiedBlocks.size()) {
                if(modifiedBlocks[modIndex].coors.z > tempBlock.coors.z) {
                    break;
                }

                if(modifiedBlocks[modIndex].coors.z == tempBlock.coors.z && modifiedBlocks[modIndex].coors.x > tempBlock.coors.x) {
                    break;
                }

                if(isSameXZ(modifiedBlocks[modIndex].coors,tempBlock.coors)) {
                    rainBlock = false;
                    break;
                } else {
                    rainBlock = true;
                    modIndex += 1;
                }
            }

            if(rainBlock) {
                if((float)rand()/RAND_MAX > 0.99) {
                    if(tempBlock.blockType > 0) {
                        increaseBlock(tempBlock);
                    }
                }
            }
        }
    }
}

void blockActions(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[]) {
    if(modifiedBlocks.size() > 0) {
        for(int i = 0; i < modifiedBlocks.size() - 1; i++) {
            if(blockActionsCheck(modifiedBlocks, i)) {
                if(modifiedBlocks[i].blockType == -1) {
                    actionBlock1(modifiedBlocks, chunkarray, inventory, i);
                }
            }
        }
        for(int i = 0; i < modifiedBlocks.size() - 1; i++) {
            if(blockActionsCheck(modifiedBlocks, i)) {
                if (modifiedBlocks[i].blockType == -2) {
                    actionBlock2(modifiedBlocks, chunkarray, inventory, i);
                }
            }
        }
        for(int i = 0; i < modifiedBlocks.size() - 1; i++) {
            if(blockActionsCheck(modifiedBlocks, i)) {
                modifiedBlocks[i + 1].quantity -= 1;
                modifiedBlocks[i + 1].coors.y -= 0.5 * 1;
                lowerAboveBlocks(modifiedBlocks[i + 1], modifiedBlocks);
                if(modifiedBlocks[i + 1].quantity <= 0) {
                    modifiedBlocks.erase(modifiedBlocks.begin() + i + 1);
                }
            }
        }
    }
}

void setUpTopBlock(blockObj& jBlock, blockObj refBlock, std::pair<int, int> offset, int blockType, float quantity) {
    jBlock = refBlock;
    jBlock.coors += glm::vec3(offset.first, 0.5 * refBlock.quantity, offset.second);
    jBlock.quantity = quantity;
    jBlock.blockType = blockType;
}

void actionBlock1(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[], int i) {
    blockObj jBlock;
    blockObj blockRef = modifiedBlocks[i];

    setUpTopBlock(jBlock, blockRef, {0,1}, modifiedBlocks[i + 1].blockType, 0.125);
    addBlockSides(jBlock, modifiedBlocks, chunkarray);
    setUpTopBlock(jBlock, blockRef, {0,-1}, 2, 0.125);
    addBlockSides(jBlock, modifiedBlocks, chunkarray);
    setUpTopBlock(jBlock, blockRef, {-1,0}, 3, 0.125);
    addBlockSides(jBlock, modifiedBlocks, chunkarray);
    setUpTopBlock(jBlock, blockRef, {1,0}, 4, 0.125);
    addBlockSides(jBlock, modifiedBlocks, chunkarray);
}

void actionBlock2(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[], int i) {
    blockObj jBlock;
    jBlock = modifiedBlocks[i + 1];

    setUpTopBlock(jBlock, modifiedBlocks[i], {0,1}, -jBlock.blockType, 0.125);
    addBlockSides(jBlock, modifiedBlocks, chunkarray);
}

bool blockRegularCheck(std::vector<blockObj>& modifiedBlocks, int index) {
    if(modifiedBlocks[index].blockType > 0) {
        if(isSameXZ(modifiedBlocks[index + 1].coors,modifiedBlocks[index].coors)) {
            if(modifiedBlocks[index].blockType == -1 ||modifiedBlocks[index].blockType == -2 ) {
                if(modifiedBlocks[index + 1].quantity >= 1) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool blockActionsCheck(std::vector<blockObj>& modifiedBlocks, int index) {
    if(modifiedBlocks[index].blockType == -1 ||modifiedBlocks[index].blockType == -2 ) {
        if(isSameXZ(modifiedBlocks[index + 1].coors,modifiedBlocks[index].coors)) {
            if(modifiedBlocks[index + 1].blockType > 0) {
                if(modifiedBlocks[index + 1].quantity >= 1) {
                    return true;
                }
            }
        }
    }
    return false;
}



void mineblock(chunkObj * chunkarray[], blockObj inventory[], Camera camera, std::vector<blockObj>& modifiedBlocks) {
    //use the closest one
    selectDetails closest;
    int a = -1;
    int b = 0;
    int c = 0;
    selectDetails sd;

    findClosestBlock(chunkarray, inventory, camera, modifiedBlocks, a, b, c, closest);

    if(a == -1 && !closest.isSelected) {
        return;
    }
    // NOTE: change above blocks if this value is changed
    float reduceAmount = 0.125;
    if(!closest.isSelected) {
        if(chunkarray[a]->renderArr[b].blockType != -1) {
            if(chunkarray[a]->renderArr[b].quantity > 0) {
                chunkarray[a]->renderArr[b].quantity -= reduceAmount;
                chunkarray[a]->renderArr[b].coors.y -= 0.5 * reduceAmount;
                addToInventory(inventory, chunkarray[a]->renderArr[b]);
                lowerAboveBlocks(chunkarray[a]->renderArr[b], modifiedBlocks);
            }
            if(chunkarray[a]->renderArr[b].quantity <= 1) {
                chunkarray[a]->renderArr[b].quantity = 1;
                chunkarray[a]->renderArr[b].coors.y  = 0.5 * 1;
                chunkarray[a]->renderArr[b].blockType = -10;
            }
        }
    } else {
        modifiedBlocks[c].quantity -= reduceAmount;
        modifiedBlocks[c].coors.y -= 0.5 * reduceAmount;
        lowerAboveBlocks(modifiedBlocks[c], modifiedBlocks);
        addToInventory(inventory, modifiedBlocks[c]);
        if(modifiedBlocks[c].quantity <= 0) {
            modifiedBlocks.erase(modifiedBlocks.begin() + c);
            if(c != modifiedBlocks.size() && c > 0) {
                if(isSameXZ(modifiedBlocks[c - 1].coors,modifiedBlocks[c].coors)) {
                    if(modifiedBlocks[c - 1].blockType == modifiedBlocks[c].blockType) {
                        if(modifiedBlocks[c].blockType > 0) {
                            modifiedBlocks[c - 1].quantity += modifiedBlocks[c].quantity;
                            modifiedBlocks[c - 1].coors.y += 0.5 * modifiedBlocks[c].quantity;
                            modifiedBlocks.erase(modifiedBlocks.begin() + c);
                        }
                    }
                }
            }
        }
    }
}

void runRainTick(float currentFrame, float& lastTick, bool& raintick) {
    raintick = false;
    if(currentFrame - lastTick > 1) {
        lastTick = currentFrame;
        raintick = true;
    }
}

