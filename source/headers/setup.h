#ifndef SETUP_H
#define SETUP_H

#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "worldObjects.h"
#include "camera.h"

int initMain(GLFWwindow **passedWin, float SCR_WIDTH, float SCR_HEIGHT,
             void (*framebuffer_size_callback)(GLFWwindow*, int, int),
             void (*mouse_callback)(GLFWwindow*, double, double),
             void (*scroll_callback)(GLFWwindow*, double, double),
             void (*key_callback)(GLFWwindow*, int, int, int, int)
            );
void setupMainShaderProjView(worldObjects& worldInit, Camera camera,float SCR_WIDTH, float SCR_HEIGHT);

void clearVariables();
void drawCenter(Shader pointShader);

#endif
