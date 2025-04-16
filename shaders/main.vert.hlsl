struct VertexInput {
    float2 position : POSITION;
    float4 color : COLOR;
};

struct VertexOutput {
    float4 position : SV_POSITION;
    float4 color : COLOR;
};

VertexOutput main(VertexInput input) {
    VertexOutput output;
    output.position.xy = input.position.xy;
    output.position.zw = float2(0.0f, 1.0f);
    output.color = input.color;
    return output;
}
