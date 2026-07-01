#version 330 core
layout(location=0) in vec3 aPos;
//layout(location=1) in vec3 aColor;
layout(location=2) in vec2 aTex;
out vec4 ocolor;
out vec2 otex;
uniform mat4 model;
uniform mat4 view;
uniform mat4 perspective;
void main(){
    gl_Position=perspective*view*model*vec4(aPos,1.0f);
    //ocolor=vec4(aColor,1.0f);
    otex=aTex;
};