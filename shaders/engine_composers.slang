
[[vk::binding(0, 0)]]
Sampler2D light;

[[vk::binding(1,0)]]
Sampler2D color;

[[vk::binding(2,0)]]
RWTexture2D output;

[shader("compute")]
[numthreads(32,32,1)]
void light_and_color(
    uint3 id: SV_DispatchThreadID
){
    int width, height;

    output.GetDimensions(
        width,
        height
    );

    if(id.x >= width || id.y >= height){
        return;
    }

    float x = ((float)id.x) / ((float)width);
    float y = ((float)id.y) / ((float)height);

    float4 v_color = color.Sample(float2(x, y));
    float4 v_light = light.Sample(float2(x, y));
    float4 res = v_color * v_light;

    output.Store(id.xy, res);
}