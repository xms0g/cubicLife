#version 410 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

layout (location = 3) in vec4 instancePosition;

uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;
out float Alive;

void main() {
    vec3 position = instancePosition.xyz;

    vec4 worldPosition = vec4(aPos + position, 1.0);

    FragPos = worldPosition.xyz;
    Normal = aNormal;
    Alive = instancePosition.w;

    gl_Position = projection * view * worldPosition;
}