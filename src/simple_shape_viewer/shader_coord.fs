#version 330 core

in vec3 LocalPosition;
out vec4 FragColour;

void main()
{
        // correct colouring but obviously fades to black in the middle
        //  surely there's a simple way to do it
        // normalising very simple and maybe this ok?
        // nice to have thicker lines, plus label?
        vec3 Colour = normalize(LocalPosition * vec3(1.0,1.0,1.0));
        FragColour = vec4(Colour, 1.0);
}