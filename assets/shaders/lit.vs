#version 330
in vec3 vertexPosition; in vec2 vertexTexCoord; in vec3 vertexNormal;
uniform mat4 mvp, matModel, matNormal;
out vec2 uv; out vec3 pos; out vec3 normal;
void main() {
    uv = vertexTexCoord;
    pos = vec3(matModel * vec4(vertexPosition, 1.0));
    normal = vec3(matNormal * vec4(vertexNormal, 0.0));
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}