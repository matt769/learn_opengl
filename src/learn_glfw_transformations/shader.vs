#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 v_in_colour;
out vec3 v_out_colour;
uniform mat4 tf;
void main()
{
   gl_Position = tf * vec4(position.x, position.y, position.z, 1.0);
   v_out_colour = v_in_colour;

}