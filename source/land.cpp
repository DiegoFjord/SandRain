// this is a comment
#include "land.h"
#include "helperFuncs.h"
#include "selectDetails.h"

void landRenderLogic(sprite& playerblock, chunkObj * chunkarray[], std::pair<int, int>& worldCoords, float& prevPosX,float& prevPosZ,std::vector<blockObj>& modifiedBlocks) {
    if(playerblock.pos.x - prevPosX > 8) {
        newLand(chunkarray, true, true, worldCoords,modifiedBlocks);
        worldCoords.first += 16;
        prevPosX += 16;
    } else if(playerblock.pos.x - prevPosX < -8) {
        newLand(chunkarray, false, true, worldCoords,modifiedBlocks);
        worldCoords.first -= 16;
        prevPosX -= 16;
    }
    if(playerblock.pos.z - prevPosZ > 8) {
        newLand(chunkarray, true,false, worldCoords,modifiedBlocks);
        worldCoords.second += 16;
        prevPosZ += 16;
    } else if(playerblock.pos.z - prevPosZ < -8) {
        newLand(chunkarray, false,false, worldCoords,modifiedBlocks);
        worldCoords.second -= 16;
        prevPosZ -= 16;
    }

}

// call the chunk render method now NOT generateChunk
void newLand(chunkObj* chunkArr[],bool dir,bool XZ, std::pair<int, int> coords, std::vector<blockObj>& modifiedBlocks) {
    // true is x false is z
    if(dir && !XZ) {
        for(int i = 0; i < 3; i++) {
            delete chunkArr[i];
        }
        for(int i = 0; i < 6; i++) {
            chunkArr[i] = chunkArr[i + 3];
        }
        for(int i = 0; i < 3; i++) {
            std::pair<int, int> blockCoords = {coords.first + (16 * i), coords.second + 48};
            chunkArr[i + 6] = new chunkObj(modifiedBlocks, blockCoords);
        }
    }
    if(!dir && !XZ) {
        for(int i = 6; i < 9; i++) {
            delete chunkArr[i];
        }
        for(int i = 8; i >= 3; i--) {
            chunkArr[i] = chunkArr[i - 3];
        }
        for(int i = 0; i < 3; i++) {
            std::pair<int, int> blockCoords = {coords.first + (16 * i), coords.second - 16};
            chunkArr[i] = new chunkObj(modifiedBlocks, blockCoords);
        }
    }
    if(!dir && XZ) {
        for(int i = 0; i < 3; i++) {
            delete chunkArr[(i*3) + 2];
        }
        for(int i = 0; i < 3; i++) {
            chunkArr[(3*i)+2] = chunkArr[(3*i)+1];
            chunkArr[(3*i)+1] = chunkArr[(3*i)];
        }
        for(int i = 0; i < 3; i++) {
            std::pair<int, int> blockCoords = {coords.first - 16, coords.second + (16*i)};
            chunkArr[i*3] = new chunkObj(modifiedBlocks, blockCoords);
        }
    }
    if(dir && XZ) {
        for(int i = 0; i < 3; i++) {
            delete chunkArr[(i*3)];
        }
        for(int i = 0; i < 3; i++) {
            chunkArr[(3*i)] = chunkArr[(3*i)+1];
            chunkArr[(3*i)+1] = chunkArr[(3*i)+2];
        }
        for(int i = 0; i < 3; i++) {
            std::pair<int, int> blockCoords = {coords.first + 48, coords.second + (16*i)};
            chunkArr[(i*3)+2] = new chunkObj(modifiedBlocks, blockCoords);
        }
    }
}

void drawLand(sprite& floorBlock, chunkObj* chunkarray[], Shader mainshader, Camera camera, std::vector<blockObj>& modifiedBlocks, worldObjects& worldInit) {
    worldInit.mainShader.use();
    blockObj closest;
    float distance = 10000;
    selectDetails sd;
    closest.blockType = 0;
    for(int i = 0; i < 9; i++) {
        blockObj tempClosest = drawChunk(floorBlock, *chunkarray[i], mainshader, camera);
        if(tempClosest.blockType == 0) {
            continue;
        }
        if(closest.blockType == 0) {
            closest = tempClosest;
        }

        sd = blockSelect(tempClosest.coors, camera.Position, camera.Front, glm::vec3(1,tempClosest.quantity,1));
        if(sd.isSelected) {
            float tempDist = sd.distance;
            if(tempDist < distance) {
                distance = tempDist;
                closest = tempClosest;
            }
        }
    }

    for(int i = 0; i < modifiedBlocks.size(); i++) {
        floorBlock.pos = modifiedBlocks[i].coors;
        floorBlock.scale.y = modifiedBlocks[i].quantity;
        int bt = modifiedBlocks[i].blockType;
        floorBlock.color = getColor(bt);
        floorBlock.draw(mainshader);

        sd = blockSelect(modifiedBlocks[i].coors, camera.Position, camera.Front, glm::vec3(1,modifiedBlocks[i].quantity,1));
        if(sd.isSelected) {
            float tempDist = sd.distance;
            if(tempDist < distance) {
                distance = tempDist;
                closest = modifiedBlocks[i];
            }
        }
    }
    if(closest.blockType != 0) {
        floorBlock.scale.y = 1.001 * closest.quantity;
        floorBlock.scale.x = 1.001;
        floorBlock.scale.z = 1.001;
        floorBlock.pos = closest.coors;
        int bt = closest.blockType;
        floorBlock.color = getColor(bt);
        floorBlock.color *= 0.8;
        floorBlock.draw(mainshader);

        floorBlock.draw(mainshader);
    }
}
// this draws a chunk and returns the closest one selected
blockObj drawChunk(sprite& floorBlock, chunkObj chunk, Shader mainshader, Camera camera) {
    float distance = 10000;
    selectDetails sd;
    int a = -1;

    floorBlock.scale.x = 1.00;
    floorBlock.scale.z = 1.00;
    for(int i = 0; i < chunk.renderArr.size(); i++) {
        floorBlock.pos = chunk.renderArr[i].coors;
        floorBlock.scale.y = chunk.renderArr[i].quantity;

        sd = blockSelect(chunk.renderArr[i].coors, camera.Position, camera.Front, glm::vec3(1,chunk.renderArr[i].quantity,1));
        if(sd.isSelected) {
            float tempDist = sd.distance;
            if(tempDist < distance) {
                distance = tempDist;
                a = i;
            }
        }
        int bt = chunk.renderArr[i].blockType;
        floorBlock.color = getColor(bt);

        floorBlock.draw(mainshader);
    }
    if(a == -1) {
        blockObj tempBlock;
        tempBlock.blockType = 0;
        return tempBlock;
    }
    return chunk.renderArr[a];
}

void setUpChunks(std::vector<blockObj> modifiedBlocks, chunkObj* chunkarray[]) {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            std::pair<int, int> blockCoords;
            blockCoords.first = 16 *j;
            blockCoords.second = 16 * i;
            chunkarray[(i*3) + j] = new chunkObj(modifiedBlocks, blockCoords);
        }
    }
}

