// The points' light and its glow, brought into the range of a screen
precision highp float;
varying vec2 v_uv;
varying vec4 v_color;
uniform sampler2D u_glow;
uniform float u_power;
void main()
{
    vec3 light = texture2D(gm_BaseTexture, v_uv).rgb * 1.15 + texture2D(u_glow, v_uv).rgb * 1.1;
    vec2 m = v_uv - 0.5;
    vec3 back = vec3(0.010, 0.013, 0.034) + vec3(0.022, 0.016, 0.050) * exp(-dot(m, m) * 7.0);
    vec3 c = 1.0 - exp(-light * u_power);
    c = back + c * (1.0 - back);
    gl_FragColor = vec4(c, 1.0);
}
