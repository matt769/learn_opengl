#version 330 core
out vec4 FragColour;

in vec3 Normal;
in vec3 FragPosition;

uniform vec3 LightPosition;
uniform vec3 LightColour;
uniform vec3 ObjectColour;
uniform vec3 ViewPosition;

void main()
{
    // ambient
    float AmbientStrength = 0.1;
    vec3 AmbientLight = AmbientStrength * LightColour;

    // diffuse
    vec3 Norm = normalize(Normal);
    vec3 LightDirection = normalize(LightPosition - FragPosition);
    float DiffStrength = max(dot(Norm, LightDirection), 0.0);
    vec3 DiffuseLight = DiffStrength * LightColour;

    // specular
    float SpecularStrength = 0.5;
    vec3 ViewDirection = normalize(ViewPosition - FragPosition);
    vec3 ReflectDirection = reflect(-LightDirection, Norm);
    float AngleContribution = pow(max(dot(ViewDirection, ReflectDirection), 0.0), 16);
    vec3 SpecularLight = SpecularStrength * AngleContribution * LightColour;

    vec3 AllLightSources = (AmbientLight + DiffuseLight + SpecularLight) * ObjectColour;
    FragColour = vec4(AllLightSources, 1.0);
}