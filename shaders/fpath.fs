#version 330 core
out vec4 fragcolor;
in vec4 ocolor;
in vec2 otex;
uniform sampler2D utexture;
uniform sampler2D utexture2;
uniform vec4 ucolor;
void main(){
fragcolor=mix(texture(utexture,otex),texture(utexture2,otex),0.5)*ucolor;
};