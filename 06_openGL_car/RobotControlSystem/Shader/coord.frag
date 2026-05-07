#version 330 core

in vec4 Color;

out vec4 FragColor;

void main()
{    
    FragColor = vec4(Color.x, Color.y, Color.z, 1.0f);
}