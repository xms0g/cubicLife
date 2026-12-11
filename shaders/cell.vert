#version 410 core

layout(location = 0) in vec4 aPos;

uniform mat4 view;
uniform mat4 projection;

void main() {
    if (aPos.w < 0.5) {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        gl_PointSize = 0.0;
        return;
    }
    gl_Position = projection * view * vec4(aPos.xyz, 1.0);
    gl_PointSize = 12.0;
}