#version 460 core

out vec4 color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform vec3 lightPosition;
uniform vec3 lightColor;

void main()
{
    gl_Position = projection * view * vec4(lightPosition, 1.0);
    gl_PointSize = 15.0;
    color = vec4(lightColor, 1.0);
}