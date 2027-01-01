// Sheets of paper, one on the other: the distance to the nearest shape says how high a place is
varying vec2 v_uv;
uniform vec4 u_size;   // cells of the field, time, width of a sheet in cells
float cell(vec2 c) { return texture2D(gm_BaseTexture, (clamp(c, vec2(0.0), u_size.xy - 1.0) + 0.5) / u_size.xy).r; }
float field(vec2 at)
{
    // nine cells together: a round line through square cells
    vec2 i = floor(at);
    vec2 f = at - i;
    vec2 a = 0.5 * (1.0 - f) * (1.0 - f);
    vec2 c = 0.5 * f * f;
    vec2 b = 1.0 - a - c;
    return a.y * (a.x * cell(i + vec2(-1.0, -1.0)) + b.x * cell(i + vec2(0.0, -1.0)) + c.x * cell(i + vec2(1.0, -1.0)))
        + b.y * (a.x * cell(i + vec2(-1.0, 0.0)) + b.x * cell(i) + c.x * cell(i + vec2(1.0, 0.0)))
        + c.y * (a.x * cell(i + vec2(-1.0, 1.0)) + b.x * cell(i + vec2(0.0, 1.0)) + c.x * cell(i + vec2(1.0, 1.0)));
}
float sheet(float d) { return clamp(floor(5.0 - d / u_size.w), 0.0, 6.0); }
vec3 colour_of(float s)
{
    if (s < 0.5) return vec3(0.055, 0.115, 0.30);
    if (s < 1.5) return vec3(0.050, 0.22, 0.42);
    if (s < 2.5) return vec3(0.055, 0.40, 0.50);
    if (s < 3.5) return vec3(0.24, 0.62, 0.52);
    if (s < 4.5) return vec3(0.98, 0.80, 0.42);
    if (s < 5.5) return vec3(0.98, 0.47, 0.27);
    return vec3(0.86, 0.20, 0.27);
}
void main()
{
    vec2 at = v_uv * u_size.xy;
    // a little wider still
    float d = (field(at) * 2.0 + field(at + vec2(0.9, 0.0)) + field(at - vec2(0.9, 0.0)) + field(at + vec2(0.0, 0.9)) + field(at - vec2(0.0, 0.9))) / 6.0;
    float mine = sheet(d);
    vec3 colour = colour_of(mine);
    // the sheets above throw a soft shadow
    float dark = 0.0;
    for (int i = 0; i < 16; i++)
    {
        float a = float(i) * 2.39996;
        vec2 o = vec2(-1.7, -2.4) + vec2(cos(a), sin(a)) * sqrt((float(i) + 0.5) / 16.0) * 2.6;
        dark += min(max(sheet(field(at + o)) - mine, 0.0), 1.0);
    }
    colour *= 1.0 - 0.52 * dark / 16.0;
    // a light edge where the paper is cut
    float up = sheet(field(at + vec2(0.35, 0.5)));
    float edge = clamp(mine - up, 0.0, 1.0);
    colour += edge * 0.10;
    float grain = fract(sin(dot(floor(gl_FragCoord.xy), vec2(12.9898, 78.233))) * 43758.5453) - 0.5;
    colour += grain * 0.018;
    vec2 m = v_uv - 0.5;
    colour *= 1.08 - 0.45 * dot(m, m);
    gl_FragColor = vec4(colour, 1.0);
}
