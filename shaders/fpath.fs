#version 330 core
in vec3 FragNorm;
in vec3 FragPos;
out vec4 fragcolor;
in vec2 otex;
uniform sampler2D texture_diffuse1;
uniform vec3 lightpos;
uniform vec3 lightcolor;
uniform vec3 lightspot;
uniform float flash_on;
float ambient_strength=0.2;
void main(){
    vec3 lightdir=normalize(lightpos-FragPos);
    float dist = distance(lightpos, FragPos);
    float attenuation = 1.0 / (1.0 + 0.00001*dist + 0.00001*dist*dist);
    float diff_cos=max(dot(FragNorm,lightdir),0.0);
    lightdir=-lightdir;
    float cone_cos=max(dot(lightspot,lightdir),0.0);
    if (cone_cos<0.9) diff_cos=0.0;
    vec3 diff=lightcolor*diff_cos*attenuation;
    vec3 ambient=lightcolor*ambient_strength;
    fragcolor=vec4(ambient+diff*flash_on,1.0)*texture(texture_diffuse1,otex);
};