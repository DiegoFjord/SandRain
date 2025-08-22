#include "handleBlock.h"
#include "block.h"
#include "camera.h"
#include "chunk.h"
#include "glm/detail/func_geometric.hpp"
#include "glm/detail/type_vec.hpp"
#include <cstdlib>
#include <utility>
#include <vector>
#include "worldObjects.h"
#include "worldVars.h"
//#include "constants.h"

void handleGravity(sprite &playerblock, float currentFrame, bool& freefall, float& initialY, float& jumpStartTime, float lastFrame, bool& spaceKey, bool isColliding, float collisionHeight) {
    float gravityMulitpilier = 5;
    float jumpingVelocity = 15;
    if (isColliding) {
        jumpStartTime = lastFrame;
    }

    if (!isColliding && spaceKey == false) {
        freefall = true;
    }

    // this handles the players gravity
    float jumpDeltaTime = currentFrame - jumpStartTime;

    if (spaceKey && !freefall) {
        float posYres = initialY + (jumpingVelocity) * jumpDeltaTime;
        playerblock.pos.y = posYres;
    } else if (!isColliding) {
        playerblock.pos.y = initialY;
    }

    playerblock.pos.y -= 0.5 * (gravityMulitpilier * 9.81) * jumpDeltaTime * jumpDeltaTime;

    if (isColliding) {
        spaceKey = false;
        freefall = false;
        initialY = collisionHeight;
        playerblock.pos.y = initialY;
    }
}

void runGravity(bool& isColliding, glm::vec3 playerPosVec, std::vector<glm::vec3>& collisionVec, worldObjects& worldInit,float currentFrame, bool& freefall) {
    isColliding = false;
    float collisionHeight = spriteFloorCollision(playerPosVec, collisionVec);
    if(collisionHeight < 0) {
        collisionHeight = gameVars::initialY;
    } else {
        isColliding = true;
    }
    handleGravity(worldInit.playerBlock, currentFrame,freefall, gameVars::initialY, gameVars::jumpStartTime, gameVars::lastFrame, gameVars::spaceKey, isColliding, collisionHeight + 1);
}


// if side colision return if x or z side
void getCollisionVec(glm::vec3 playerPos, chunkObj * chunkArray[], std::vector<glm::vec3>& collisionVec) {
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < chunkArray[i]->renderArr.size(); j++) {
            blockObj tempBlock= chunkArray[i]->renderArr[j];
            if (abs(playerPos.x - tempBlock.coors.x) < 1) {
                if (abs(playerPos.y - tempBlock.coors.y) < 1.0 + (0.5 * tempBlock.quantity)) {
                    if (abs(playerPos.z - tempBlock.coors.z) < 1) {
                        glm::vec3 tempVec3;
                        tempVec3 = tempBlock.coors;
                        tempVec3.y += 0.5 * tempBlock.quantity;
                        collisionVec.push_back(tempVec3);
                    }
                }
            }
        }
    }

}
void getCollisionVec(glm::vec3 playerPos, std::vector<blockObj>& blockVec, std::vector<glm::vec3>& collisionVec) {
    for (int i = 0; i < blockVec.size(); i++) {
        if (abs(playerPos.x - blockVec[i].coors.x) < 1) {
            if (abs(playerPos.y - blockVec[i].coors.y) < 1.0 + (0.5 * blockVec[i].quantity)) {
                if (abs(playerPos.z - blockVec[i].coors.z) < 1) {
                    glm::vec3 tempVec3;
                    tempVec3 = blockVec[i].coors;
                    tempVec3.y += 0.5 * blockVec[i].quantity;
                    collisionVec.push_back(tempVec3);
                }
            }
        }
    }
}

float spriteFloorCollision(glm::vec3 playerCoors, std::vector<glm::vec3>& CollisionVec) {
    for(int i = 0; i < CollisionVec.size(); i++) {
        if(CollisionVec[i].y <= playerCoors.y) {
            return CollisionVec[i].y;
        }
    }
    return -1;
}

std::pair<bool,bool> spriteSideCollision(glm::vec3 playerCoors,std::vector<glm::vec3>& collisionVec) {
    // only collide with the closest side
    std::pair<int, int> tempPair = {0,0};
    int side = 0;
    float distance = 10000;
    for(int i = 0; i < collisionVec.size(); i++) {
        if(collisionVec[i].y > playerCoors.y) {
            glm::vec3 tempVec = collisionVec[i];
            tempVec.y = playerCoors.y;
            float tempdistance = glm::distance(playerCoors, tempVec);
            if(tempdistance < distance) {
                distance = tempdistance;
                if (abs(collisionVec[i].x - playerCoors.x) <  abs(collisionVec[i].z - playerCoors.z)) {
                    tempPair.first = true;
                } else {
                    tempPair.second = true;
                }

            }
        }
    }
    return tempPair;
}

void handleCollisions(sprite& playerblock, Camera camera,float movX, float movZ, std::pair<int, int> dir) {
    // handle side collisions
    if (dir.first)
    {
        glm::vec3 moveVec;
        glm::vec3 normalforward;
        // calculate the forward movement
        moveVec = camera.Front;
        moveVec.y = 0;
        normalforward = normalize(moveVec);
        playerblock.pos.z -= normalforward.z * movZ * 9.81;

        ////calculate the left right movement
        moveVec = camera.Right;
        moveVec.y = 0;
        normalforward = normalize(moveVec);
        playerblock.pos.z -= normalforward.z * movX * 9.81;
    }
    if (dir.second)
    {
        glm::vec3 moveVec;
        glm::vec3 normalforward;
        // calculate the forward movement
        moveVec = camera.Front;
        moveVec.y = 0;
        normalforward = normalize(moveVec);
        playerblock.pos.x -= normalforward.x * movZ * 9.81;

        ////calculate the left right movement
        moveVec = camera.Right;
        moveVec.y = 0;
        normalforward = normalize(moveVec);
        playerblock.pos.x -= normalforward.x * movX * 9.81;
    }

}

void movesprite(sprite &s, Camera camera, float movZ, float movX)
{
    glm::vec3 moveVec;
    glm::vec3 normalforward;
    // calculate the forward movement
    moveVec = camera.Front;
    moveVec.y = 0;
    normalforward = normalize(moveVec);
    s.pos.x += normalforward.x * movZ * 9.81;
    s.pos.z += normalforward.z * movZ * 9.81;

    ////calculate the left right movement
    moveVec = camera.Right;
    moveVec.y = 0;
    normalforward = normalize(moveVec);
    s.pos.x += normalforward.x * movX * 9.81;
    s.pos.z += normalforward.z * movX * 9.81;
}



