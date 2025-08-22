#include "helperFuncs.h"

bool isSameXZ(glm::vec3 vec1, glm::vec3 vec2) {
    if(vec1.x == vec2.x) {
        if(vec1.z == vec2.z) {
            return true;
        }
    }
    return false;
}

// xz offsets for side faces
std::pair<int, int>getXYAdd(int face) {
    std::pair<int, int> tempPair;
    if(face == 1) {
        tempPair = {-1,0};
    }
    if(face == 2) {
        tempPair = {1,0};
    }
    if(face == 5) {
        tempPair = {0,-1};
    }
    if(face == 6) {
        tempPair = {0,1};
    }
    return tempPair;
}

// used to check if player block above land
bool isBlockAbove(blockObj inputBlock,const std::vector<blockObj>& blockVec) {
    for(int i = 0; i < blockVec.size(); i++) {
        if(isSameXZ(inputBlock.coors, blockVec[i].coors)) {
            if(inputBlock.coors.y < blockVec[i].coors.y) {
                float inputBlockTop = inputBlock.coors.y + (0.5 * inputBlock.quantity);
                float blockVecBottom = blockVec[i].coors.y - (0.5 * blockVec[i].quantity);
                if(blockVecBottom - inputBlockTop > 0) {
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}

//only for modified blocks
bool isSpaceAbove(std::vector<blockObj>& modifiedBlocks, int index) {
    if(index + 1 == modifiedBlocks.size()) {
        return true;
    }

    if(isSameXZ(modifiedBlocks[index].coors,modifiedBlocks[index + 1].coors)) {
        float inputBlockTop = modifiedBlocks[index].coors.y + ( 0.5 * modifiedBlocks[index].quantity);
        float blockVecBottom =modifiedBlocks[index + 1].coors.y - ( 0.5 * modifiedBlocks[index + 1].quantity);
        if(blockVecBottom - inputBlockTop >= 0.125) {
            return true;
        } else {
            return false;
        }
    }
    return true;

}

// get array index given x and z coordinates
std::pair<int, int> grabLandIndex(glm::vec3 origin, glm::vec3 blockPlace ) {
    std::pair<int, int> coordinates;
    glm::vec3 location = blockPlace - origin;
    if (location.x < 0 || location.y < 0 || location.z < 0) {
        coordinates.first = -1;
        return coordinates;
    }

    int x = location.x;
    int z = location.z;
    coordinates.first = 3*(z/16) + (x/16);
    x = x % 16;
    z = z % 16;
    coordinates.second = (16*z) + (x);
    return coordinates;
}

// used to orderblocks from largest to the smallest
bool GreaterBlock(blockObj BO1, blockObj BO2) {
    if(BO1.coors.z > BO2.coors.z) {
        return true;
    } else if(BO1.coors.z < BO2.coors.z ) {
        return false;
    } else if(BO1.coors.x > BO2.coors.x) {
        return true;
    } else if(BO1.coors.x < BO2.coors.x) {
        return false;
    } else if (BO1.coors.y > BO2.coors.y) {
        return true;
    }
    return false;
}


selectDetails blockSelect(glm::vec3 blockPos, glm::vec3 camPos, glm::vec3 front, glm::vec3 blockScale) {
    //location of the closest block
    //grab the block position
    selectDetails returnDetails;

    glm::vec3 frontCopy;
    float distance = 1000;
    float scale = 1; // change this later
    float totalDis; // this is the distance of all 3 coordinates together

    if (abs(front.x) > 0.001) {
        scale = blockScale.x;
        // first face vector check
        frontCopy = front / front.x;
        distance = ((blockPos.x - (0.5 * scale)) - camPos.x);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.y = frontCopy.y + camPos.y;
        frontCopy.z = frontCopy.z + camPos.z;
        if (abs(blockPos.y - frontCopy.y) < (0.5 * blockScale.y)) {
            if (abs(blockPos.z - frontCopy.z) < (0.5 * blockScale.z)) {
                if (distance * front.x > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 1;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }

        // second face vector check
        frontCopy = front / front.x;
        distance = ((blockPos.x + (0.5 * scale)) - camPos.x);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.y = frontCopy.y + camPos.y;
        frontCopy.z = frontCopy.z + camPos.z;
        if (abs(blockPos.y - frontCopy.y) < (0.5 * blockScale.y)) {
            if (abs(blockPos.z - frontCopy.z) < (0.5 * blockScale.z)) {
                if (distance * front.x > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 2;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }

    }


    if (abs(front.y) > 0.001) {
        scale = blockScale.y;
        // first face vector check
        frontCopy = front / front.y;
        distance = ((blockPos.y - (0.5 * scale)) - camPos.y);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.z = frontCopy.z + camPos.z;
        frontCopy.x = frontCopy.x + camPos.x;
        if (abs(blockPos.z - frontCopy.z) < (0.5 * blockScale.z)) {
            if (abs(blockPos.x - frontCopy.x) < (0.5 * blockScale.x)) {
                if (distance * front.y > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 3;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }

        // second face vector check
        frontCopy = front / front.y;
        distance = ((blockPos.y + (0.5 * scale)) - camPos.y);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.z = frontCopy.z + camPos.z;
        frontCopy.x = frontCopy.x + camPos.x;
        if (abs(blockPos.z - frontCopy.z) < (0.5 * blockScale.z)) {
            if (abs(blockPos.x - frontCopy.x) < (0.5 * blockScale.x)) {
                if (distance * front.y > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 4;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }
    }

    if (abs(front.z) > 0.001) {
        scale = blockScale.z;
        // first face vector check
        frontCopy = front / front.z;
        distance = ((blockPos.z - (0.5 * scale)) - camPos.z);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.x = frontCopy.x + camPos.x;
        frontCopy.y = frontCopy.y + camPos.y;
        if (abs(blockPos.x - frontCopy.x) < (0.5 * blockScale.x)) {
            if (abs(blockPos.y - frontCopy.y) < (0.5 * blockScale.y)) {
                if (distance * front.z > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 5;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }

        // second face vector check
        frontCopy = front / front.z;
        distance = ((blockPos.z + (0.5 * scale)) - camPos.z);
        frontCopy = frontCopy * distance;
        totalDis = glm::distance(glm::vec3(0, 0, 0), frontCopy);
        frontCopy.x = frontCopy.x + camPos.x;
        frontCopy.y = frontCopy.y + camPos.y;
        if (abs(blockPos.x - frontCopy.x) < (0.5 * blockScale.x)) {
            if (abs(blockPos.y - frontCopy.y) < (0.5 * blockScale.y)) {
                if (distance * front.z > 0) {
                    returnDetails.isSelected = true;
                    if (returnDetails.distance > totalDis) {
                        returnDetails.face = 6;
                        returnDetails.distance = totalDis;
                    }
                }
            }
        }
    }

    return returnDetails;
}


glm::vec3 getColor(int bt) {
    glm::vec3 colorVec;
    switch (bt) {
// these are the sand blocks
    case 0:
        colorVec = glm::vec3(0.9, 0.9, 0.9);
        break;
    case 1:
        colorVec = glm::vec3(0.1, 0.1, 0.1);
        break;
    case 2:
        colorVec = glm::vec3(0.5,0.1, 0.1);
        break;
    case 3:
        colorVec = glm::vec3(0.1, 0.5, 0.1);
        break;
    case 4:
        colorVec = glm::vec3(0.1, 0.1, 0.5);
        break;
    //these are the built blocks
    case -1:
        colorVec = glm::vec3(0.5, 0.5, 0.2);
        break;
    case -2:
        colorVec = glm::vec3(0.5, 0.2, 0.2);
        break;
    case -3:
        colorVec = glm::vec3(0.2, 0.5, 0.2);
        break;
    case -4:
        colorVec = glm::vec3(0.2, 0.2, 0.5);
        break;
    case -5:
        colorVec = glm::vec3(0.2, 0.5, 0.5);
        break;
    case -10:
        colorVec = glm::vec3(0.9, 0.9, 0.9);
        break;
    default:
        colorVec = glm::vec3(0.9,0.0,0.0);
        break;
    }
    return colorVec;
}

void findClosestBlock(chunkObj* chunkarray[], blockObj inventory[], Camera camera, std::vector<blockObj>& modifiedBlocks, int& a, int& b,int& c,selectDetails& closest ) {
    //use the closest one
    selectDetails sd;

    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < chunkarray[i]->renderArr.size(); j++) {
            blockObj tempBlock= chunkarray[i]->renderArr[j];
            sd = blockSelect(tempBlock.coors, camera.Position, camera.Front, glm::vec3(1,tempBlock.quantity,1));
            if(sd.isSelected) {
                float tempDist = sd.distance;
                if(tempDist < closest.distance) {
                    closest.distance = tempDist;
                    a = i;
                    b = j;
                    closest.face = sd.face;
                    closest.isSelected = false;
                }
            }
        }
    }
    for(int i = 0; i < modifiedBlocks.size(); i++) {
        sd = blockSelect(modifiedBlocks[i].coors, camera.Position, camera.Front, glm::vec3(1,modifiedBlocks[i].quantity,1));
        if(sd.isSelected) {
            float tempDist = sd.distance;
            if(tempDist < closest.distance) {
                closest.distance = tempDist;
                c = i;
                closest.face = sd.face;
                closest.isSelected = true;
            }
        }
    }

}

