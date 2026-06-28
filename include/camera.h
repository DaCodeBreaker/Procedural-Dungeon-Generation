#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


class Camera{
    public:
    
    glm::vec3 camerapos;
    glm::vec3 camerafront;
    glm::vec3 worldup;

    float cameraspeed;


    Camera(glm::vec3 camerapos,glm::vec3 camerafront,glm::vec3 worldup);

    glm::mat4 getView();
    void getCameraMovement(char direction,float cameraspeed);
    void getCameraMovementX(char direction,float cameraspeed);
    void getCameraMovementY(char direction,float cameraspeed);
    void getMouseMovement(float yaw,float pitch);

};
