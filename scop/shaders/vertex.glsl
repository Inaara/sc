#version 330 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Color;
layout(location = 2) in vec2 a_TexCoord;

out vec3 v_Color;
out vec2 v_TexCoord;
out vec3 v_Normal;
out vec3 v_FragPos;

uniform mat4 u_MVP;
uniform mat4 u_Model;

void main() {
    gl_Position = u_MVP * vec4(a_Position, 1.0);
    v_FragPos = vec3(u_Model * vec4(a_Position, 1.0));
    
    // Calculate normal from position (for smooth shading)
    v_Normal = normalize(a_Position);
    
    v_Color = a_Color;
    v_TexCoord = a_TexCoord;
}