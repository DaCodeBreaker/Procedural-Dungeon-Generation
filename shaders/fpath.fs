#version 330 core
out vec4 fragcolor;
uniform vec3 ocolor;
//in vec2 otex;
uniform sampler2D utexture;
uniform sampler2D utexture2;

void main(){
    fragcolor=vec4(ocolor,1.0);
};