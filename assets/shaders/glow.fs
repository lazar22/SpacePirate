#version 330
in vec2 fragTexCoord; in vec4 fragColor;
uniform float edge, time;
out vec4 color;
void main() {
    vec2 p = fragTexCoord * 2.0 - 1.0;
    float d = clamp((length(p) - edge) / (1.0 - edge), 0.0, 1.0);
    float a = atan(p.y, p.x);
    float rays = 1.0 + 0.25 * sin(a * 13.0 + time * 0.3) * sin(a * 7.0 - time * 0.2);
    float glow = (0.7 * exp(-d * 14.0 / rays) + 0.3 * exp(-d * 4.0)) * (1.0 - d) * (1.0 - d);
    color = vec4(fragColor.rgb, glow * fragColor.a);
}