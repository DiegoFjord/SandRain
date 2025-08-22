// this is a comment
#include "setup.h"
#include "camera.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <filesystem>

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


int initMain(GLFWwindow **passedWin, float SCR_WIDTH, float SCR_HEIGHT,
             void (*framebuffer_size_callback)(GLFWwindow*, int, int),
             void (*mouse_callback)(GLFWwindow*, double, double),
             void (*scroll_callback)(GLFWwindow*, double, double),
             void (*key_callback)(GLFWwindow*, int, int, int, int)

            )
{

    std::cout << "Current path is " << std::filesystem::current_path()
              << std::endl;

    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    GLFWwindow *window =
        glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "block jump", NULL, NULL);
    *passedWin = window;

    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, key_callback);

    // tell GLFW to capture our MOUSE
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    return 0;
}


void setupMainShaderProjView(worldObjects& worldInit, Camera camera,float SCR_WIDTH, float SCR_HEIGHT) {
    worldInit.mainShader.use();
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    worldInit.mainShader.setMat4("projection", projection);

    // camera/view transformation
    glm::mat4 view = camera.GetViewMatrix();
    worldInit.mainShader.use();
    worldInit.mainShader.setMat4("view", view);
    worldInit.mainShader.setVec3("viewPos", camera.Position);

}

void clearVariables() {
    gameVars::movX = 0;
    gameVars::movZ = 0;
    gameVars::rmKey = false;
    gameVars::lmKey = false;
}


void drawCenter(Shader pointShader) {
    // this draws a point at the center of the screen
    glEnable(GL_PROGRAM_POINT_SIZE);
    pointShader.use();
    glDrawArrays(GL_POINTS, 0, 20);
    glDisable(GL_PROGRAM_POINT_SIZE);
}

