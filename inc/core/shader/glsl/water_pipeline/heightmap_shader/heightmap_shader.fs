#version 460

out vec4 FragColor;

in float Height;

void main()
{
    FragColor = vec4(Height, 0.0, 0.0, 1.0);
}