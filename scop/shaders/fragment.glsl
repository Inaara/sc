#version 330 core

in vec3 v_Color;
in vec2 v_TexCoord;
in vec3 v_Normal;
in vec3 v_FragPos;

out vec4 FragColor;

uniform sampler2D u_Texture;
uniform float u_TextureBlend;

void main() {
    // Lighting setup
    vec3 lightPos = vec3(5.0, 5.0, 5.0);
    vec3 lightColor = vec3(1.0, 1.0, 1.0);
    
    // Ambient lighting (soft base light)
    float ambientStrength = 0.4;
    vec3 ambient = ambientStrength * lightColor;
    
    // Diffuse lighting (directional)
    vec3 norm = normalize(v_Normal);
    vec3 lightDir = normalize(lightPos - v_FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;
    
    // Combine lighting
    vec3 lighting = ambient + diffuse;
    
    // Apply lighting to color
    vec4 colorFromVertex = vec4(v_Color * lighting, 1.0);
    vec4 colorFromTexture = texture(u_Texture, v_TexCoord);
    
    // Apply lighting to texture too
    colorFromTexture.rgb *= lighting;
    
    // Smooth blend between colors and texture
    FragColor = mix(colorFromVertex, colorFromTexture, u_TextureBlend);
}