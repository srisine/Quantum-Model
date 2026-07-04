#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in float aIntensity; 

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out float vIntensity;

void main()
{
    vIntensity = aIntensity;
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    
    gl_PointSize = (50.0 + (aIntensity * 10.0)) / gl_Position.w; 
}
