#ifndef LAND_H
#define LAND_H

#include "block.h"
#include "chunk.h"
#include "sprite.h"
#include "camera.h"
#include "worldObjects.h"

void newLand(chunkObj* chunkArr[],bool dir,bool XZ, std::pair<int, int> coords, std::vector<blockObj>& modifiedBlocks);
void drawLand(sprite& floorBlock, chunkObj* chunkarray[], Shader mainshader, Camera camera, std::vector<blockObj>& modifiedBlocks, worldObjects& worldInit);
blockObj drawChunk(sprite& floorBlock, chunkObj chunk, Shader mainshader,  Camera camera);
void landRenderLogic(sprite& playerblock, chunkObj * chunkarray[], std::pair<int, int>& worldCoords, float& prevPosX,float& prevPosZ,std::vector<blockObj>& modifiedBlocks);
void setUpChunks(std::vector<blockObj> modifiedBlocks, chunkObj* chunkarray[]);

#endif
