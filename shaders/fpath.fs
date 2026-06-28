#version 330 core
out vec4 fragcolor;
uniform vec3 ocolor;
in vec2 otex;
uniform sampler2D utexture;

void main(){
    fragcolor=texture(utexture,otex);
};