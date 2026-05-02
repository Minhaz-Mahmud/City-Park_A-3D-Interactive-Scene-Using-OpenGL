#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 vertexColor;   // interpolated to fragment shader

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;         // for animation
uniform vec4 vertColor1;    //  first color  
uniform vec4 vertColor2;    //  second color 

void main() {
    FragPos   = vec3(model * vec4(aPos, 1.0));
    Normal    = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords;
    vertexColor=vertColor1;

    // Animate between vertColor1 and vertColor2 
    float wave = sin(FragPos.x * 0.3 + time * 0.5) *
                 cos(FragPos.z * 0.3 + time * 0.4) * 0.5 + 0.5;

   // vertexColor = vec4(mix(vertColor1.rgb, vertColor2.rgb, wave), 1.0);
   

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
