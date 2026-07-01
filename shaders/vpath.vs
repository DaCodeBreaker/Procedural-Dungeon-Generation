#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec2 aTex;
layout(location=2) in vec3 aNorm;

out vec3 FragPos;
out vec3 FragNorm;
out vec2 otex;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main(){
    gl_Position=projection*view*model*vec4(aPos,1.0f);
    otex=aTex;
    FragPos=vec3(model*vec4(aPos,1.0));
    FragNorm = normalize(mat3(transpose(inverse(model))) * aNorm);
};