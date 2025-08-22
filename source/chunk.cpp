#include "chunk.h"

void chunkObj::generateHeightMap(int x, int z) {
    int modIndex = 0;
    float modHeight = 0;
    //assume a 256 array length
    for(int i = 0; i < 16; i++) {
        for(int j = 0; j < 16; j++) {
            int index = (i*16)+j;

            float length = 2.5;
            float height;
            height = sin(0.2*(x + j));
            height += sin(0.2*(z + i));
            // make it a fraction of 8
            height *= 8;
            height = floor(height);
            height /= 8;

            height += 5;
            heightMap[index] = height;

            //heightMap[index] = 5;

            modHeight = heightMap[index];
            while(modIndex < modifiedBlocks.size()) {
                if(modifiedBlocks[modIndex].coors.z > z + i) {
                    break;
                }

                if(modifiedBlocks[modIndex].coors.z == z + i && modifiedBlocks[modIndex].coors.x > x + j) {
                    break;
                }

                if(modifiedBlocks[modIndex].coors.x == x + j && modifiedBlocks[modIndex].coors.z == z + i) {
                    if(modifiedBlocks[modIndex].blockType > 0) {
                        modHeight = modifiedBlocks[modIndex].coors.y - (0.5 * modifiedBlocks[modIndex].quantity);
                    }
                    break;
                } else {
                    modIndex += 1;
                }
            }
            heightMap[index] += modHeight - heightMap[index];
        }
    }
}

//check surrounding columns
void chunkObj::setRenderArr() {
    for(int i = 0; i < 16; i++) {
        for(int j = 0; j < 16; j++) {
            blockObj tempBlock;
            tempBlock.blockType = 1;
            tempBlock.coors.x = j + chunkCoords.first;
            tempBlock.coors.z = i + chunkCoords.second;
            tempBlock.coors.y = 0.5 * heightMap[(i*16)+j];
            tempBlock.quantity = heightMap[(i*16)+j];
            renderArr.push_back(tempBlock);
        }
    }
}

