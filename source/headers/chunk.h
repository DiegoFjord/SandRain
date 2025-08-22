#ifndef CHUNK_H
#define CHUNK_H
#include "block.h"
#include <vector>


class chunkObj {
public:
    // we need to set the modified blocks and the chunkCoords
    std::vector<blockObj> renderArr;
    std::vector<blockObj>& modifiedBlocks;
    std::pair<int, int> chunkCoords;
    float heightMap[256];

    void generateHeightMap(int x, int z);
    void setRenderArr(); //this calls functions with a block and adds passing blocks to vectors

    /* pushed to different git because i decided to go with columns instead of blocks
    bool blockDeleted(int locX, int locZ, int locY,int& minedArrInd);
    bool blockSurrounded(int locX, int locZ, int locY);
    void addBlocktoArr(int j, int i, int k);
    void setRenderArrBlocks();
    void setRenderArrCols();
    */

    chunkObj(std::vector<blockObj>& modifiedBlocks,std::pair<int, int> chunkCoords): modifiedBlocks(modifiedBlocks) {
        this->chunkCoords = chunkCoords;
        generateHeightMap(chunkCoords.first,chunkCoords.second);
        setRenderArr();
    }
};

#endif
