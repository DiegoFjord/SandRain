#ifndef EDITBLOCKS_H
#define EDITBLOCKS_H

#include "block.h"
#include "camera.h"
#include "chunk.h"
#include <vector>

// manipulating blocks
void runMineAndPlace(float currentFrame, float& mineTick, Camera camera);
void lowerAboveBlocks(blockObj iblock, std::vector<blockObj>& blockVec);
void addBlock(blockObj inventoryBlock, blockObj curBlock, std::vector<blockObj>& modifiedBlocks);
void mineblock(chunkObj * chunkarray[], blockObj inventory[], Camera camera, std::vector<blockObj>& modifiedBlocks);
void addToModList(std::vector<blockObj>& modifiedBlocks, blockObj insertBlock);
void increaseBlock(blockObj& iBlock);
bool addBlockSides(blockObj iBlock,std::vector<blockObj>& blockVec, chunkObj* chunkarray[]);
void placeblock(chunkObj* chunkarray[], blockObj inventory[], std::vector<blockObj>& modifiedBlocks, Camera camera, int inventoryPlace);
void blockActions(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[]);
void rain(std::vector<blockObj>& modifiedBlocks, chunkObj *chunkArray[], bool tick);
void actionBlock1(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[], int i);
void actionBlock2(std::vector<blockObj>& modifiedBlocks, chunkObj **chunkarray, blockObj inventory[], int i);
bool blockRegularCheck(std::vector<blockObj>& modifiedBlocks, int index);
bool blockActionsCheck(std::vector<blockObj>& modifiedBlocks, int index);
void setUpTopBlock(blockObj& jBlock, blockObj refBlock, std::pair<int, int> offset, int blockType, float quantity);
void runRainTick(float currentFrame, float& lastTick, bool& raintick);

#endif
