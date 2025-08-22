// this is a comment
#include "inventory.h"
#include "helperFuncs.h"

void addToInventory(blockObj inventory[], blockObj blockRef) {
    if(blockRef.blockType == -10) {
        return;
    }
    // if item is in inventory add to it if less than 100
    for(int i = 0; i < 9; i++) {
        if(inventory[i].blockType == blockRef.blockType && inventory[i].quantity < 128) {
            inventory[i].quantity += 0.125;
            return;
        }
    }

    for(int i = 0; i< 9; i++) {
        if(inventory[i].blockType == 0) {
            inventory[i].blockType = blockRef.blockType;
            inventory[i].quantity += 0.125;
            return;
        }
    }
}



bool updateInventory(blockObj inventory[], int inventoryPlace) {
    for(int i = 0; i < 9; i++) {
        if (inventory[inventoryPlace].blockType != 0 ) {
            if (inventory[inventoryPlace].quantity > 0) {
                inventory[inventoryPlace].quantity -= 0.125;
                return true;
            }
        }
    }
    return false;
}


void renderInventory(sprite& IBlock, Shader IShader, blockObj inventory[], int inventoryPlace) {
    IShader.use();
    IBlock.pos.y = -1.2;
    IBlock.pos.z = 0;
    IBlock.rotAmount = (float)glfwGetTime()/100;
    IBlock.rotY = 1;
    for(int i = 0; i < 9; i++) {
        IBlock.pos.y = -1.2;
        IBlock.scale = glm::vec3(0.05,0.005 * inventory[i].quantity, 0.05);
        IBlock.pos.y += 0.5 * 0.005 * inventory[i].quantity;
        IBlock.pos.x = -0.875 + (0.08 * i);
        int bt = inventory[i].blockType;
        glm::vec3 colorVec = getColor(bt);
        if (inventoryPlace == i) {
            colorVec *= 0.7;
        }
        IBlock.color = colorVec;
        IBlock.draw(IShader);
    }
}


void setUpInventory(blockObj inventory[], worldObjects& worldInit) {
    for(int i = 0; i < 2; i++) {
        inventory[i].blockType = -i - 1;
        inventory[i].quantity = 1;
    }
    for(int i = 2; i < 9; i++) {
        inventory[i].blockType = 0;
        inventory[i].quantity = 0.125;
    }

    glm::mat4 InventoryView = glm::lookAt(glm::vec3(0.0f, -0.5f, 0.5f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    worldInit.inventoryShader.use();
    worldInit.inventoryShader.setMat4("view", InventoryView);


}


void clearInventory(blockObj inventory[], int inventoryPlace) {
    if (inventory[inventoryPlace].quantity <= 0) {
        inventory[inventoryPlace].blockType = 0;
        inventory[inventoryPlace].quantity = 0.125;
    }
}
