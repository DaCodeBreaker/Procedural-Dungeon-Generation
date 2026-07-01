#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader{
    public:
    unsigned int progID;

    Shader(const char*vpath,const char* fragpath);

    void use();
    void setBool(const std::string &name,bool value) const;
    void setInt(const std::string &name,int value) const;
    void setFloat(const std::string &name,float value) const;
    void setVec3(const std::string &name,glm::vec3(value)) const;
    void setMatrix(const std::string &name,glm::mat4 value) const;
};
