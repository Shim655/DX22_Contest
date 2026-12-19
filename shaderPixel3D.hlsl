

Texture2D tex : register(t0);
SamplerState samplerState : register(s0);

cbuffer LightBuffer : register(b0)
{
    bool LightEnable;
    float3 Dummy0;

    float3 LightDirection;
    float Dummy1;
}

#define MAX_POINT_LIGHT (16)

struct PointLight
{
    float3 position;
    float intensity;
    float4 color;
    float range;
    float3 dummy;
};

//struct PointLights_ConstantBuffer
//{
//    PointLight pointLights[MAX_POINT_LIGHT];
//    int lightCount;
//    int dummy[3];
//};

cbuffer PointLightBuffer : register(b1)
{
    PointLight pointLights[MAX_POINT_LIGHT];
    int lightCount;
    int3 dummy;
}

cbuffer ColorBuffer : register(b2)
{
    float4 colorBuffer;
}

float4 main(in float4 position : SV_Position,
            in float4 normal : NORMAL0, //ノーマルゼロ
			in float2 texcoord : TEXCOORD0,
			in float4 color : COLOR0,
            in float3 worldPosition : POSITION1) : SV_TARGET
{
    if(LightEnable == false)
    {
        //テクスチャー
        return colorBuffer * tex.Sample(samplerState, texcoord);
    }
    
    
    float3 light = { 0.0f, 0.0f, 0.0f };
    
    for (int i = 0; i < lightCount; i++)
    {
        const float3 distanceVector = worldPosition - pointLights[i].position;
        float distanceSqr =
        distanceVector.x * distanceVector.x +
        distanceVector.y * distanceVector.y +
        distanceVector.z * distanceVector.z;
        if (distanceSqr > pointLights[i].range * pointLights[i].range)
        {
            continue;
        }
        
        if (distanceSqr == 0.0f)
        {
            distanceSqr = 1.0f;
        }
        float3 colorLight = pointLights[i].color.rgb;
        colorLight.r *= pointLights[i].intensity;
        colorLight.g *= pointLights[i].intensity;
        colorLight.b *= pointLights[i].intensity;
        
        light += float3(colorLight.r / distanceSqr, colorLight.g / distanceSqr, colorLight.b / distanceSqr);
    }
    
    
    //テクスチャー
    float4 outColor = color * tex.Sample(samplerState, texcoord);
    
    
    outColor.rgb *= light;
   
    
    return outColor;
}