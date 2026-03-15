#version 330 core
// uniform vec3 Colour;

in vec3 v_out_colour;
out vec4 FragColour;

void main()
{
//     FragColour = vec4(Colour, 1.0);
        FragColour = vec4(v_out_colour, 1.0);
//         FragColour = vec4(1.0, 0.0, 0.0, 1.0);
}