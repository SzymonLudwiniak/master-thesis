#version 460 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

uniform vec3 viewPos;

struct Material {
    sampler2D texture_diffuse1;
    sampler2D texture_specular1;
};
uniform Material material;

struct Light {
    vec4 positionAndRadius;
    vec4 colorAndIntensity;
    vec4 diffuse;
    vec4 specular;
};

layout(std430, binding = 0) buffer LightBuffer {
    Light lights[];
};
uniform int lightCount;

void main()
{
    // vec3 globalAmbient = vec3(0.9) * texture(material.texture_diffuse1, TexCoord).rgb;
    vec3 globalAmbient = vec3(0.6, 0.6, 1.0);

    vec3 totalLighting = vec3(0.0);

    for(int i = 0; i < lightCount; i++) {
        Light light = lights[i];
        float radius = light.positionAndRadius.w;
        float intensity = light.colorAndIntensity.w;
        float dist = length(light.positionAndRadius.xyz - FragPos);
        float x = min(dist / radius, 1.0);
        float attenuation = 1.0 - x*x;
        attenuation = attenuation * attenuation;
        // diffuse 
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(light.positionAndRadius.xyz - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = light.diffuse.xyz * diff * texture(material.texture_diffuse1, TexCoord).rgb;
        
        // specular
        vec3 viewDir = normalize(viewPos - FragPos);
        vec3 reflectDir = reflect(-lightDir, norm);  
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
        vec3 specular = light.specular.xyz * spec * texture(material.texture_specular1, TexCoord).rgb;
            
        vec3 lightValue = (diffuse + specular) * light.colorAndIntensity.xyz;
        totalLighting += lightValue * intensity * attenuation;
    }
    totalLighting += globalAmbient;
    FragColor = vec4(totalLighting, texture(material.texture_diffuse1, TexCoord).a);
}