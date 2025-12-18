#version 330 core

out vec4 frag_color;

in vec3 v_normal;
in vec3 v_frag_pos;

uniform vec3 u_light_pos;
uniform vec3 u_view_pos;
uniform vec3 u_color;

void main()
{
    // Ambient
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * u_color;
    
    // Diffuse
    vec3 norm = normalize(v_normal);
    vec3 lightDir = normalize(u_light_pos - v_frag_pos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_color;
    
    // Specular
    float specularStrength = 0.1;
    vec3 viewDir = normalize(u_view_pos - v_frag_pos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16.0);
    vec3 specular = specularStrength * spec * vec3(1.0);
    
    vec3 result = ambient + diffuse + specular;
    frag_color = vec4(result, 1.0);
}