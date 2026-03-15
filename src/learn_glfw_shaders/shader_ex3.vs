#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 v_in_colour;
out vec4 v_out;

void main()
{
   gl_Position = vec4(position.x, position.y, position.z, 1.0);
   v_out = gl_Position;

}