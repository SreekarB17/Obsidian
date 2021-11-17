#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 Normal;
out vec3 FragPos;
out vec2 TexCoord;

uniform mat4 uModel;
uniform mat4 uInvModel;
uniform mat4 uMVP;


void main()
{
    gl_Position = uMVP * vec4(aPos, 1.0);
    FragPos = vec3(vec4(aPos, 1.0) * uModel);
    Normal = aNormal * mat3(transpose(uInvModel));
    TexCoord = aTexCoord;
}