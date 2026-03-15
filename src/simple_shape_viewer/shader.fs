#version 330 core
uniform vec3 ObjectColour;

out vec4 FragColour;

void main()
{
        FragColour = vec4(ObjectColour, 1.0);
}