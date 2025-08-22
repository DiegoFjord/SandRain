#ifndef WORLDOBJECTS_H
#define WORLDOBJECTS_H

#include "Shader.h"
#include "sprite.h"
#include "worldVars.h"



struct worldObjects {
    // shaders
    Shader mainShader;
    Shader pointShader;
    Shader inventoryShader;

    // sprites
    sprite blockSprite;

    sprite floorSprite;
    sprite playerBlock;
    sprite inventoryBlock;

    worldObjects(std::string path, std::string VSmain, std::string FSmain, std::string VSpoint, std::string FSpoint, std::string VSinventory, std::string FSinventory)
        : mainShader((path + VSmain).c_str(), (path + FSmain).c_str()), pointShader((path + VSpoint).c_str(), (path + FSpoint).c_str()), inventoryShader((path + VSinventory).c_str(), (path + FSinventory).c_str())
    {

    }

    void setUpBlocks() {
        // setup reference block
        blockSprite.setInds(gameVars::blockInd, sizeof(gameVars::blockInd));
        blockSprite.setVerts(gameVars::block, sizeof(gameVars::block));
        blockSprite.initialize();

        floorSprite = blockSprite;
        floorSprite.spriteSetup(glm::vec3(0,0,0), glm::vec3(1,1,1), glm::vec3(0,1,0));

        playerBlock = blockSprite;
        playerBlock.spriteSetup(glm::vec3(0,10,0), glm::vec3(1,2,1), glm::vec3(0.5,0.5,0.5));

        inventoryBlock = blockSprite;
        inventoryBlock.spriteSetup(glm::vec3(-7.5,-7.5,-20),glm::vec3(1,1,1), glm::vec3(1,0,0));
    }

};

#endif
