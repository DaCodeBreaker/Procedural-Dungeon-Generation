#include <glad/glad.h>
#include <shader.h>


Shader::Shader(const char* vpath,const char* fragpath)
{
    std::string vcode,fragcode;
    std::ifstream vfile;
    std::ifstream fragfile;
    vfile.exceptions(
    std::ifstream::failbit |
    std::ifstream::badbit
);

fragfile.exceptions(
    std::ifstream::failbit |
    std::ifstream::badbit
);
    try 
    {
        vfile.open(vpath);
        fragfile.open(fragpath);
        std::stringstream vstream,fragstream;
        vstream << vfile.rdbuf();
        fragstream <<fragfile.rdbuf();
        vcode=vstream.str();
        fragcode=fragstream.str();
        }
    catch(std::ifstream::failure e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
    }

    const char* vshadercode=vcode.c_str();
    const char* fragshadercode=fragcode.c_str();

    unsigned int vshader,fragshader;
    int success;
    vshader=glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vshader,1,&vshadercode,NULL);
    glCompileShader(vshader);
    glGetShaderiv(vshader,GL_COMPILE_STATUS,&success);
    if (!success) std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << std::endl;
    
    fragshader=glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragshader,1,&fragshadercode,NULL);
    glCompileShader(fragshader);
    glGetShaderiv(fragshader,GL_COMPILE_STATUS,&success);
    if (!success) std::cout << "ERROR::SHADER::FRAG::COMPILATION_FAILED\n" << std::endl;

    progID=glCreateProgram();
    glAttachShader(progID,vshader);
    glAttachShader(progID,fragshader);
    glLinkProgram(progID);

    glGetProgramiv(progID,GL_LINK_STATUS,&success);
    if (!success) std::cout << "ERROR::PROGLINKING_FAILED\n" << std::endl;

    glDeleteShader(vshader);
    glDeleteShader(fragshader);
}

void Shader::use(){
    glUseProgram(progID);
}

void Shader::setBool(const std::string &name,bool value) const
{
    glUniform1i(glGetUniformLocation(progID,name.c_str()),(int)value);
}

void Shader::setInt(const std::string &name,int value) const
{
    glUniform1i(glGetUniformLocation(progID,name.c_str()),value);
}

void Shader::setFloat(const std::string &name,float value) const
{
    glUniform1f(glGetUniformLocation(progID,name.c_str()),value);
}
void Shader::setVec3(const std::string &name,glm::vec3 value) const
{
    glUniform3fv(glGetUniformLocation(progID,name.c_str()),1,glm::value_ptr(value));
}
void Shader::setMatrix(const std::string &name,glm::mat4 value) const
{
    glUniformMatrix4fv(glGetUniformLocation(progID,name.c_str()),1,GL_FALSE,glm::value_ptr(value));
}


