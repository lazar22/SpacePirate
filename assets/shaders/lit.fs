#version 330
in vec2 uv; in vec3 pos; in vec3 normal;
uniform sampler2D texture0; uniform vec4 colDiffuse;
uniform vec3 sunPos, lightColor;
uniform float ambient;
out vec4 color;
void main() {
    vec4 tex = texture(texture0, uv) * colDiffuse;
    float day = max(dot(normalize(normal), normalize(sunPos - pos)), 0.0);
    color = vec4(tex.rgb * (ambient + day * lightColor), tex.a);
}