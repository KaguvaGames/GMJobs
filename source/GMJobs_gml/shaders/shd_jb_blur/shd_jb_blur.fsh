precision highp float;
varying vec2 v_uv;
varying vec4 v_color;
uniform vec2 u_step;
void main()
{
    vec3 sum = vec3(0.0);
    float all = 0.0;
    for (int i = -9; i <= 9; i++)
    {
        float w = exp(-float(i * i) * 0.028);
        sum += texture2D(gm_BaseTexture, v_uv + u_step * float(i)).rgb * w;
        all += w;
    }
    gl_FragColor = vec4(sum / all, 1.0);
}
