#include <glad/glad.h>
#include <camera.h>

Camera::Camera(glm::vec3 camerapos,glm::vec3 camerafront,glm::vec3 worldup){
    this->camerapos = camerapos;
    this->camerafront = camerafront;
    this->worldup = worldup;
    

    

    
}

glm::mat4 Camera::getView(){
    return glm::lookAt(camerapos,camerapos+camerafront,worldup);
}

void Camera::getCameraMovementX(char direction,float cameraspeed){
    this->cameraspeed=cameraspeed;
    if (direction=='W') camerapos+=glm::vec3(camerafront.x,0.0f,0.0f)*cameraspeed;

    if (direction=='S') camerapos-=glm::vec3(camerafront.x,0.0f,0.0f)*cameraspeed;
            
        
    if (direction=='A') camerapos-=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;
        
        
     if (direction=='D') camerapos+=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;
        
}

void Camera::getCameraMovementY(char direction,float cameraspeed){
    cameraspeed=cameraspeed;
    if (direction=='W') camerapos+=glm::vec3(0.0f,camerafront.y,0.0f)*cameraspeed;

    if (direction=='S') camerapos-=glm::vec3(0.0f,camerafront.y,0.0f)*cameraspeed;
        
    if (direction=='A') camerapos-=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;
    
     if (direction=='D') camerapos+=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;

}



void Camera::getCameraMovement(char direction,float cameraspeed){
    cameraspeed=cameraspeed;
    if (direction=='W') camerapos+=glm::vec3(camerafront.x,camerafront.y,0.0f)*cameraspeed;

    if (direction=='S') camerapos-=glm::vec3(camerafront.x,camerafront.y,0.0f)*cameraspeed;
        
    if (direction=='A') camerapos-=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;
    
     if (direction=='D') camerapos+=glm::normalize(glm::cross(camerafront,worldup))*cameraspeed;

}


void Camera::getMouseMovement(float yaw,float pitch){
    if (pitch >89.0f) pitch=89.0f;
    if (pitch<-89.0f) pitch=-89.0f;
    glm::vec3 direction=glm::vec3(1.0f);
    direction.x=cos(glm::radians(pitch))*cos(glm::radians(yaw));
    direction.y=cos(glm::radians(pitch))*sin(glm::radians(yaw));
    direction.z=sin(glm::radians(pitch));
    camerafront=glm::normalize(direction);
}

