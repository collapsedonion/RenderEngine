
[[vk::binding(0,0)]]
RWTexture2D input;
[[vk::binding(1,0)]]
RWTexture2D output;

float3 linearToSRGB(float3 linearColor)
{
    linearColor = max(linearColor, 0.0);
    float3 low  = linearColor * 12.92;
    float3 high = 1.055 * pow(linearColor, 1.0 / 2.4) - 0.055;
    return select(linearColor <= 0.0031308, low, high);
}


[shader("compute")]
[numthreads(32,32,1)]
void gamma_correct(uint3 id: SV_DispatchThreadID){

    uint width;
    uint height;
    input.GetDimensions(width, height);

    if(id.x > width || id.y > height){
        return;
    }

    float4 src = input.Load(id.xy);

    float3 r = linearToSRGB(src.rgb);

    output.Store(id.xy, float4(r, 1.0));
}