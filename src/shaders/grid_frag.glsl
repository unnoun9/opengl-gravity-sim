#version 330 core

out vec4 frag_color;

in vec3 v_normal;
in vec3 v_frag_pos;
in float v_displacement;

uniform vec3 u_light_pos;
uniform vec3 u_view_pos;
uniform vec3 u_color;

void main()
{
    // Ambient
    float ambientStrength = 0.2;
    vec3 ambient = ambientStrength * vec3(1.0);
    
    // Diffuse
    vec3 norm = normalize(v_normal);
    vec3 lightDir = normalize(u_light_pos - v_frag_pos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * vec3(1.0);
    
    // Specular
    float specularStrength = 0.1;
    vec3 viewDir = normalize(u_view_pos - v_frag_pos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16.0);
    vec3 specular = specularStrength * spec * vec3(1.0);
    
    // Color mixing based on displacement
    float color_intensity = clamp(abs(v_displacement) * 0.3, 0.0, 1.0);
    vec3 base_col = vec3(0.95, 0.93, 0.90);
    vec3 deep_col = vec3(0.75, 0.82, 0.92);
    vec3 displacement_color = mix(base_col, deep_col, color_intensity);
    
    vec3 result = (ambient + diffuse + specular) * displacement_color;
    frag_color = vec4(result, 1.0);
}