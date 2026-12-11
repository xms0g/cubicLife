#version 410 core
in vec3 FragPos;
in vec3 Normal;
in float Alive;

out vec4 FragColor;

void main() {
    if (Alive < 0.5)
        discard;

    vec3 N = normalize(Normal);
    vec3 L = normalize(vec3(-0.5, 1.0, 0.5));

    float diffuse = max(dot(N, L), 0.0);

    vec3 baseColor = vec3(0.15, 0.8, 0.35);
    vec3 ambient = baseColor * 0.15;
    vec3 lighting = baseColor * diffuse;

    FragColor = vec4(ambient + lighting, 1.0);
}