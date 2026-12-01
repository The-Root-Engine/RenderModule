// Root Engine / Render Module

// Include it first!
// #include "Common.rsh"

struct FMegaShaderPixel
{
    vec3 WorldLocation;
    vec3 WorldNormal;
};

FMegaShaderPixel MegaShader_UnpackPixel(in uint32 InMeshID, in uint32 InPrimitiveID, in vec2 InPixelCoord)
{
    FMegaShaderPixel Result;

    FSceneStaticMesh SceneStaticMesh = Scene.StaticMeshes[InMeshID];

    uint I0 = MegaIndexBuffer.Indices[SceneStaticMesh.GeometryInfo.IndexOffset + InPrimitiveID * 3u + 0u];
    uint I1 = MegaIndexBuffer.Indices[SceneStaticMesh.GeometryInfo.IndexOffset + InPrimitiveID * 3u + 1u];
    uint I2 = MegaIndexBuffer.Indices[SceneStaticMesh.GeometryInfo.IndexOffset + InPrimitiveID * 3u + 2u];

    uint G0 = I0 + SceneStaticMesh.GeometryInfo.VertexOffset;
    uint G1 = I1 + SceneStaticMesh.GeometryInfo.VertexOffset;
    uint G2 = I2 + SceneStaticMesh.GeometryInfo.VertexOffset;

    vec3 P0 = (SceneStaticMesh.Transform * vec4(MegaVertexBuffer.Vertices[G0].Location, 1.0)).xyz;
    vec3 P1 = (SceneStaticMesh.Transform * vec4(MegaVertexBuffer.Vertices[G1].Location, 1.0)).xyz;
    vec3 P2 = (SceneStaticMesh.Transform * vec4(MegaVertexBuffer.Vertices[G2].Location, 1.0)).xyz;

    // 3. Проекция в Clip Space
    vec4 C0 = FrameData.CameraViewProj * vec4(P0, 1.0);
    vec4 C1 = FrameData.CameraViewProj * vec4(P1, 1.0);
    vec4 C2 = FrameData.CameraViewProj * vec4(P2, 1.0);

    vec2 S0 = (C0.xy / vec2(C0.w)) * 0.5 + vec2(0.5);
    vec2 S1 = (C1.xy / vec2(C1.w)) * 0.5 + vec2(0.5);
    vec2 S2 = (C2.xy / vec2(C2.w)) * 0.5 + vec2(0.5);

    S0 = vec2(S0.x * FrameData.ScreenSize.x, (1.0 - S0.y) * FrameData.ScreenSize.y);
    S1 = vec2(S1.x * FrameData.ScreenSize.x, (1.0 - S1.y) * FrameData.ScreenSize.y);
    S2 = vec2(S2.x * FrameData.ScreenSize.x, (1.0 - S2.y) * FrameData.ScreenSize.y);
    
    float Denom = (S1.y - S2.y) * (S0.x - S2.x) + (S2.x - S1.x) * (S0.y - S2.y);
    // if(abs(Denom) < 1e-6)
    // {
    //     Result.WorldLocation = P0;
    //     Result.WorldNormal = normalize(cross(P1 - P0, P2 - P0));
    //     return Result;
    // }
    
    float W0 = ((S1.y - S2.y) * (InPixelCoord.x - S2.x) + (S2.x - S1.x) * (InPixelCoord.y - S2.y)) / Denom;
    float W1 = ((S2.y - S0.y) * (InPixelCoord.x - S2.x) + (S0.x - S2.x) * (InPixelCoord.y - S2.y)) / Denom;
    float W2 = 1.0 - W0 - W1;

    vec3 InvW = vec3(1.0) / vec3(C0.w, C1.w, C2.w);

    vec3 InterpolatedW = vec3(W0, W1, W2) * InvW;
    float WSum = InterpolatedW.x + InterpolatedW.y + InterpolatedW.z;
    InterpolatedW /= vec3(WSum);

    Result.WorldLocation = InterpolatedW.x * P0 + InterpolatedW.y * P1 + InterpolatedW.z * P2;
    Result.WorldNormal = normalize(cross(P1 - P0, P2 - P0));

    return Result;
}
