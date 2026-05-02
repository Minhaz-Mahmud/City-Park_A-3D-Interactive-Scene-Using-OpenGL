#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 vertexColor;

uniform vec3 viewPos;
uniform vec4 objectColor;
uniform bool useTexture;
uniform sampler2D diffuseTexture;
uniform vec2 texScale;
uniform float dirLightOn;
uniform float pointLightOn;
uniform float ambOn;
uniform float diffOn;
uniform float specOn;
uniform int blendMode;
uniform float spotLightOn;   

void main() {
    vec3 baseColor;
    if (useTexture) {
        vec3 texColor = vec3(texture(diffuseTexture, TexCoords * texScale));
        if (blendMode == 1)
            baseColor = texColor * vertexColor.rgb * 2.0;
        else if (blendMode == 2)
            baseColor = texColor * objectColor.rgb * 2.0;
        else
            baseColor = texColor;
    }
    else {
        baseColor = objectColor.rgb;
    }



    // LIGHTING 
    vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3));
    vec3 N = normalize(Normal);
    vec3 V = normalize(viewPos - FragPos);
    vec3 R = reflect(-lightDir, N);

    float shininess = (blendMode == 1) ? 256.0 : 32.0;
    //float specStr   = (blendMode == 1) ?   0.9 :  0.3;
    float specStr = 1.5;   

    vec3 ambient  = ambOn  * 0.4 * baseColor;   
    vec3 diffuse  = diffOn * dirLightOn * max(dot(N, lightDir), 0.0) * baseColor;
    vec3 specular = specOn * dirLightOn * pow(max(dot(V, R), 0.0), shininess) * vec3(specStr);


    
    //pointLights
    vec3 lampPositions[2];
    lampPositions[0] = vec3(-18.0, 7.5, 20.0);
    lampPositions[1] = vec3( 13.0, 7.5, 20.0);
    for (int i = 0; i < 2; i++) {
        vec3 lDir = normalize(lampPositions[i] - FragPos);
        vec3 lR   = reflect(-lDir, N);
        float dist = length(lampPositions[i] - FragPos);
        float att  = 1.0 / (1.0 + 0.09*dist + 0.032*dist*dist);
        diffuse  += diffOn  * pointLightOn * max(dot(N, lDir), 0.0) * baseColor * att * vec3(1.0, 1.0, 0.8);
        specular += specOn  * pointLightOn * pow(max(dot(V, lR), 0.0), shininess) * vec3(0.5) * att;
    }

    // SPOTLIGHTS 
  

    vec3  spotPos[2];
    vec3  spotDir[2];
    vec3  spotCol[2];
    float innerCut[2];
    float outerCut[2];

    spotPos[0]  = vec3( 22.0, 12.0, -14.0);
    spotDir[0]  = normalize(vec3(0.0, -1.0, 0.0));
    spotCol[0]  = vec3(1.0, 0.95, 0.8);              
    innerCut[0] = cos(radians(15.0));
    outerCut[0] = cos(radians(25.0));

    spotPos[1]  = vec3(-32.0, 20.0, -22.0);
    spotDir[1]  = normalize(vec3(0.0, -1.0, 0.0));
    spotCol[1]  = vec3(0.8, 0.9, 1.0);                
    innerCut[1] = cos(radians(20.0));
    outerCut[1] = cos(radians(35.0));

    for (int i = 0; i < 2; i++) {
        vec3  lDir    = normalize(spotPos[i] - FragPos);
        float theta   = dot(lDir, normalize(-spotDir[i]));
        float eps     = innerCut[i] - outerCut[i];
        float intensity = clamp((theta - outerCut[i]) / eps, 0.0, 1.0);

        if (theta > outerCut[i]) {
            vec3  lR   = reflect(-lDir, N);
            float dist = length(spotPos[i] - FragPos);
            float att  = 1.0 / (1.0 + 0.05*dist + 0.01*dist*dist);

            diffuse  += diffOn * spotLightOn * intensity * att
                      * max(dot(N, lDir), 0.0) * baseColor * spotCol[i];
            specular += specOn * spotLightOn * intensity * att
                      * pow(max(dot(V, lR), 0.0), shininess) * spotCol[i] * specStr;
        }
    }

    FragColor = vec4(ambient + diffuse + specular, objectColor.a);
}