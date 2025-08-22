#ifndef sprite_H
#define sprite_H
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "glm/detail/func_trigonometric.hpp"
#include "glm/detail/type_vec.hpp"



class sprite {

private:
    float* verts;
    unsigned int* inds;
    int vSize;
    int iSize;
    unsigned int VAO, VBO, EBO;
    unsigned int pVAO, pVBO, pEBO;

    static void initialize(unsigned int* VAO, unsigned int* VBO, unsigned int* EBO, int vSize, int iSize, float* verts, unsigned int* inds) {
        glGenVertexArrays(1, VAO);
        glGenBuffers(1, VBO);
        glGenBuffers(1, EBO);

        glBindVertexArray(*VAO);

        glBindBuffer(GL_ARRAY_BUFFER, *VBO);
        glBufferData(GL_ARRAY_BUFFER, vSize, verts, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, iSize, inds, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }


public:
    //unsigned int texture;
    float rotX, rotY, rotZ, rotAmount;
    glm::vec3 pos;
    glm::vec3 scale;
    glm::vec3 color;

    enum shape { square, circle, plane };
    shape spriteShape;

    glm::mat4 model;


    static std::vector<sprite*> collisionVec;

    //functions
    void initialize() {
        initialize(&VAO, &VBO, &EBO, vSize, iSize, verts, inds);
    }

    void setVerts(float v[], int vsize) {
        verts = v;
        vSize = vsize;
    }
    void setInds(unsigned int i[], int isize) {
        inds = i;
        iSize = isize;
    }

    void attachToCollisions() {
        collisionVec.push_back(this);
    }
    // maybe use the shader.use in here?
    void draw(const Shader& mainShader) {
        model = glm::mat4(1.0);
        model = glm::translate(model, pos);
        if (rotX != 0 || rotY != 0 || rotZ != 0) {
            model = glm::rotate(model, glm::degrees(rotAmount), glm::vec3(rotX, rotY, rotZ));
        }
        model = glm::scale(model, scale);

        unsigned int modeler = glGetUniformLocation(mainShader.ID, "model");
        glUniformMatrix4fv(modeler, 1, GL_FALSE, glm::value_ptr(model));

        unsigned int baseColor = glGetUniformLocation(mainShader.ID, "baseColor");
        glUniform3f(baseColor, color.x, color.y, color.z);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, iSize, GL_UNSIGNED_INT, 0);
    }
    ~sprite() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);

    }


    sprite() {
        scale = glm::vec3(1,1,1);
        pos = glm::vec3(0,0,0);
        rotX = 0;
        rotY = 0;
        rotZ = 0;
        rotAmount = 0;
        spriteShape = square;
    }
    void spriteSetup(glm::vec3 pos,glm::vec3 scale,glm::vec3 color ) {
        this->scale = scale;
        this->pos = pos;
        this->color = color;
        rotX = 0;
        rotY = 0;
        rotZ = 0;
        rotAmount = 0;
        spriteShape = square;
    }


};


#endif
