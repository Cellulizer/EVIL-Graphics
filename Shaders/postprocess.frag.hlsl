#include "Uniforms.hlsli"
#include "Utils.hlsli"
Texture2D<float4> basemap_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState basemap_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);
 
cbuffer ObjectUniforms : register(OBJECT_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Object object;
}

cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
}

cbuffer LightUniforms : register(LIGHT_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Lights lights;
}

cbuffer MaterialUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}

struct Input
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

struct Output
{
    float4 color : SV_Target0;
};

Output main(Input input)
{
    Output output;
    float2 uv = input.texcoord;
    // float pixelizer = ((frame.time * 12.0f) % 25.0f) * 20.0f;
    // uv = floor(uv * pixelizer) / pixelizer;
    if (material.iparams[0] & PIXELATE)
        uv = floor(uv * 100.0) / 100.0;
    if (material.iparams[0] & WAVE)
        uv.x += sin(frame.time + uv.y * 40.0) * 0.01;
 
    float3 color = basemap_texture.Sample(basemap_sampler, uv).rgb;
    
    // if (fmod(input.position.y, 12.0) < 3.0)
        // color *= 0.66;
    if (material.iparams[0] & GRAYSCALE)
        color = dot(color, float3(0.299, 0.587, 0.114));
    if (material.iparams[0] & INVERT)
        color = float3(1, 1, 1) - color;
    if (material.iparams[0] & TINT)
        color *= material.baseColor.rgb;
    if (material.iparams[0] & POSTERIZE)
    {
        float levels = max(2.0, (float) 4);
        color = floor(color * (levels - 1.0) + 0.5) / (levels - 1.0);
    }
    if (material.iparams[0] & GRAIN)
        color += (Random(input.position.xy + frame.time) - 0.5) * 0.25;
    if ((material.iparams[0] & SCANLINE) && fmod(input.position.y, 3.0) < 1.0)
        color *= 0.75;
    if (material.iparams[0] & VIGNETTE)
        color *= 1.0 - smoothstep(0.3, 0.8, distance(uv, float2(0.5, 0.5)));
    
    output.color = float4(color, 1.0);

    return output;
}