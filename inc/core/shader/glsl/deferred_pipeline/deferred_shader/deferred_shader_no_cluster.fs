#version 460 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpec;

uniform vec3 viewPos;

struct Light {
    vec4 positionAndRadius;
    vec4 colorAndIntensity;
    vec4 diffuse;
    vec4 specular;
};
layout(std430, binding = 11) buffer LightBuffer {
    Light lights[];
};
uniform int lightCount;

struct VPL {
    vec4 positionAndRadius;
    vec4 colorAndIntensity;
};
layout(std430, binding = 1) buffer VPLBuffer { 
    VPL vpls[]; 
};
layout (std430, binding = 3) buffer VPLCounterBuffer {
    uint dynamicVPLCount;
};

struct Cluster {
    uint headNodeIndex;
    uint count;
};
layout(std430, binding = 12) buffer ClusterBuffer {
    Cluster clusters[];
};

struct VPLNode {
    uint vplIndex;
    uint nextNodeIndex;
};
layout(std430, binding = 13) buffer LightIndexBuffer { 
    VPLNode nodes[]; // not needed but dont want to modify code of different classes ://
};


uniform mat4 view;
uniform mat4 projection;
uniform float zNear; // not needed but dont want to modify code of different classes ://
uniform float zFar; // not needed but dont want to modify code of different classes ://
uniform uvec3 gridSize;

void main()
{
    vec3 FragPos = texture(gPosition, TexCoord).rgb;
    vec3 viewDir = normalize(viewPos - FragPos.xyz);
    float specularVal = texture(gAlbedoSpec, TexCoord).a;
    vec3 norm = texture(gNormal, TexCoord).rgb;
    vec3 diff = texture(gAlbedoSpec, TexCoord).rgb;

    vec3 globalAmbient = vec3(0.05) * texture(gAlbedoSpec, TexCoord).rgb;
    vec3 totalLighting = vec3(0.0);

    for(int i = 0; i < lightCount; i++) {
        Light light = lights[i];
        float radius = light.positionAndRadius.w;
        float intensity = light.colorAndIntensity.w;
        float dist = length(light.positionAndRadius.xyz - FragPos.xyz);
        float x = min(dist / radius, 1.0);
        float attenuation = 1.0 - x*x;
        attenuation = attenuation * attenuation;

        // diffuse 
        vec3 lightDir = normalize(light.positionAndRadius.xyz - FragPos.xyz);
        vec3 reflectDir = reflect(-lightDir, norm);

        vec3 diffuse = max(dot(norm, lightDir), 0.0) * light.diffuse.xyz * diff;
        
        // specular
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        float spec = pow(max(dot(norm, halfwayDir), 0.0), 16.0);
        vec3 specular = light.specular.xyz * spec * specularVal;
            
        vec3 lightValue = (diffuse + specular) * light.colorAndIntensity.xyz;
        totalLighting += lightValue * intensity * attenuation;
    }

    vec3 totalVplLighting = vec3(0.0);
    
    for (uint vplIdx = 0; vplIdx < dynamicVPLCount; vplIdx++) { 
        
        vec3 vplPos = vpls[vplIdx].positionAndRadius.xyz;
        float radius = vpls[vplIdx].positionAndRadius.w;

        vec3 L = vplPos - FragPos;
        float distSq = dot(L, L);
        float radiusSq = radius * radius;

        if(distSq < radiusSq) {
            float dist = sqrt(distSq);

            float x = dist / radius;
            float attenuation = pow(1.0 - x*x, 3.0);

            totalVplLighting += 
                vpls[vplIdx].colorAndIntensity.rgb * vpls[vplIdx].colorAndIntensity.w * diff * attenuation;
        }
    }

    float vplEnergy = length(totalVplLighting);

    float fadeStart = 0.25;
    float fadeEnd   = 0.45;

    float fade = smoothstep(fadeStart, fadeEnd, vplEnergy);
    totalVplLighting *= fade;

    FragColor = vec4(totalLighting + totalVplLighting, 1.0);
}