#version 330 core
in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D diffuseMap;
uniform bool useTexture;
uniform vec3 objectColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float shininess;
uniform bool isSun;   // NEW flag for emissive sun

void main() {
    vec3 baseColor;
    if (useTexture)
        baseColor = texture(diffuseMap, TexCoord).rgb;
    else
        baseColor = objectColor;

    if (isSun) {
        // Emissive glow, ignore lighting
        FragColor = vec4(baseColor * 2.0, 1.0);
        return;
    }

    // === Normal Phong lighting ===
    float ambientStrength = 0.15;
    vec3 ambient = ambientStrength * baseColor;

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * baseColor;

    float specularStrength = 0.6;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = specularStrength * spec * vec3(1.0);

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
