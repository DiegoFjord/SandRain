#include <cmath>
#include <cstdlib>
#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <math.h>
#include <utility>
#include <string>
#include <vector>

#include "Shader.h"
#include "camera.h"
#include "glm/detail/type_vec.hpp"
#include "sprite.h"
#include "handleBlock.h"
#include "editBlocks.h"
#include "inventory.h"
#include "land.h"
#include "setup.h"
#include "worldObjects.h"
#include "worldVars.h"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void runBaseGame(worldObjects& worldInit, bool& isColliding, bool& raintick, float& currentFrame, bool& freefall, float& mineTick);

// settings
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;
// camera
Camera camera(glm::vec3(0.0f, 20.0f, 20.0f));
float lastX = (float)SCR_WIDTH / 2.0;
float lastY = (float)SCR_HEIGHT / 2.0;
bool firstMouse = true;

int main()
{
    GLFWwindow *window = nullptr;
    initMain(&window, SCR_WIDTH, SCR_HEIGHT, framebuffer_size_callback, mouse_callback, scroll_callback, key_callback);

    worldObjects worldInit("../source/shaders/","VSshader.glsl","FSshader.glsl","VSpoint.glsl","FSpoint.glsl","VSinventory.glsl","FSinventory.glsl" );
    worldInit.setUpBlocks();

    // add chuncks to chunk array
    setUpChunks( gameVars::modifiedBlocks, gameVars::chunkarray);
    setUpInventory(gameVars::inventory, worldInit);

    bool freefall = false;
    float mineTick = 0;
    bool raintick = false;
    bool isColliding = false;
    while (!glfwWindowShouldClose(window))
    {
        // timing
        float currentFrame = static_cast<float>(glfwGetTime());
        gameVars::deltaTime = currentFrame - gameVars::lastFrame;

        // input
        processInput(window);

        // restet buffer
        glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        // stencil
        glStencilFunc(GL_ALWAYS, 1, 0xFF);
        glStencilMask(0xFF);

        //this draws the inventory
        renderInventory(worldInit.inventoryBlock, worldInit.inventoryShader, gameVars::inventory, gameVars::inventoryPlace);

        glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
        glStencilMask(0x00);

        runBaseGame(worldInit, isColliding, raintick, currentFrame, freefall, mineTick);

        clearInventory(gameVars::inventory, gameVars::inventoryPlace);
        clearVariables();

        gameVars::lastFrame = currentFrame;

        drawCenter(worldInit.pointShader);

        // you need these so the buffer clears correct
        glStencilMask(0xFF);
        glStencilFunc(GL_ALWAYS, 1, 0xFF);

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // glfw: terminate, clearing all previously allocated GLFW resources.
    glfwTerminate();
    return 0;
}

void runBaseGame(worldObjects& worldInit, bool& isColliding, bool& raintick, float& currentFrame, bool& freefall, float& mineTick) {
    // camera/view transformation
    setupMainShaderProjView(worldInit, camera, SCR_WIDTH, SCR_HEIGHT);

    // move player
    movesprite(worldInit.playerBlock, camera, gameVars::movZ, gameVars::movX);

    // draw the floor
    drawLand(worldInit.floorSprite, gameVars::chunkarray, worldInit.mainShader, camera, gameVars::modifiedBlocks, worldInit);

    // set the camera position equal to the block
    camera.Position = worldInit.playerBlock.pos;
    camera.Position.y += 1;

    // grab colliding items
    std::vector<glm::vec3> collisionVec;
    getCollisionVec(worldInit.playerBlock.pos, gameVars::modifiedBlocks, collisionVec);
    getCollisionVec(worldInit.playerBlock.pos, gameVars::chunkarray, collisionVec);

    // gravity
    runGravity(isColliding, worldInit.playerBlock.pos, collisionVec, worldInit, currentFrame, freefall);

    // handle collisions
    std::pair<bool, bool> sideCollideBool = spriteSideCollision(worldInit.playerBlock.pos, collisionVec);
    handleCollisions(worldInit.playerBlock, camera, gameVars::movX, gameVars::movZ, sideCollideBool);

    //rain
    runRainTick(currentFrame, gameVars::lastTick, raintick);
    rain(gameVars::modifiedBlocks, gameVars::chunkarray, raintick);

    //render new land
    landRenderLogic(worldInit.playerBlock, gameVars::chunkarray, gameVars::worldCoords, gameVars::prevPosX, gameVars::prevPosZ, gameVars::modifiedBlocks);
    runMineAndPlace(currentFrame, mineTick,camera);
    blockActions(gameVars::modifiedBlocks, gameVars::chunkarray, gameVars::inventory);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        //camera.ProcessKeyboard(FORWARD, deltaTime);
        gameVars::movZ = gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        //camera.ProcessKeyboard(LEFT, deltaTime);
        gameVars::movX = -gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        //camera.ProcessKeyboard(BACKWARD, deltaTime);
        gameVars::movZ = -gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        //camera.ProcessKeyboard(RIGHT, deltaTime);
        gameVars::movX = gameVars::deltaTime;
    }
    //
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        gameVars::movZ = gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        gameVars::movX = gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        gameVars::movZ = -gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        gameVars::movX = -gameVars::deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        gameVars::spaceKey = true;
    }
    if( glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT)== GLFW_PRESS) {
        gameVars::rmKey = true;
    }
    if( glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)== GLFW_PRESS) {
        gameVars::lmKey = true;
    }
    // if something happens return true
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_E && action == GLFW_PRESS) {
        gameVars::inventoryPlace += 1;
        if(gameVars::inventoryPlace >= 9) {
            gameVars::inventoryPlace = 0;
        }
    }
}
// glfw: whenever the window size changed (by OS or user resize) this callback
// function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width
    // and height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow *window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset =
        lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}
// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}
