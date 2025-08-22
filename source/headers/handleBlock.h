#ifndef HANDLEBLOCK_H
#define HANDLEBLOCK_H

#include <vector>
#include "block.h"
#include "camera.h"
#include "sprite.h"
#include "chunk.h"
#include <cmath>
#include <vector>
#include "sprite.h"
#include "camera.h"
#include "worldObjects.h"

//this file will handle collisions and gravity of the playerblock
void handleGravity(sprite &playerblock, float currentFrame, bool& freefall, float& initialY, float& jumpStartTime, float lastFrame, bool& spaceKey, bool isColliding, float collisionHeight);
void runGravity(bool& isColliding, glm::vec3 playerPosVec, std::vector<glm::vec3>& collisionVec, worldObjects& worldInit,float currentFrame, bool& freefall);
void movesprite(sprite &s, Camera camera, float movZ, float movX);
void getCollisionVec(glm::vec3 playerPos, std::vector<blockObj>& blockVec, std::vector<glm::vec3>& collisoinVec);
void getCollisionVec(glm::vec3 playerPos, chunkObj* blockVec[], std::vector<glm::vec3>& collisoinVec);
float spriteFloorCollision(glm::vec3 playerCoors, std::vector<glm::vec3>& CollisionVec);
std::pair<bool,bool> spriteSideCollision(glm::vec3 playerCoors,std::vector<glm::vec3>& collisionVec);
void handleCollisions(sprite& playerblock, Camera camera,float movX, float movZ, std::pair<int, int> dir);

#endif
