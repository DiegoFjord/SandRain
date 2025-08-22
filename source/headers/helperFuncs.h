#ifndef HELPERFUNCS_H
#define HELPERFUNCS_H

#include <vector>
#include "block.h"
#include "chunk.h"
#include "selectDetails.h"
#include "camera.h"

bool isSpaceAbove(std::vector<blockObj>& modifiedBlocks, int index);
bool isBlockAbove(blockObj inputBlock,const std::vector<blockObj>& blockVec);
bool isSameXZ(glm::vec3 vec1, glm::vec3 vec2);
std::pair<int, int>getXYAdd(int face);
std::pair<int, int> grabLandIndex(glm::vec3 origin, glm::vec3 blockPlace );
bool GreaterBlock(blockObj BO1, blockObj BO2);
void findClosestBlock(chunkObj* chunkarray[], blockObj inventory[], Camera camera, std::vector<blockObj>& modifiedBlocks, int& a, int& b,int& c,selectDetails& closest );
selectDetails blockSelect(glm::vec3 blockPos, glm::vec3 camPos, glm::vec3 front, glm::vec3 blockScale);
glm::vec3 getColor(int bt);

#endif
