// Root Engine / Render Module

#extension GL_EXT_buffer_reference : require
#extension GL_EXT_shader_explicit_arithmetic_types_int64 : require

#define uint32 uint
#define int32 int
#define uint64 uint64_t
#define FErolyssaAddress uint64_t

#define EXAMPLE_RENDERING_DRAWS_MAX 2048
#define EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES 1024
#define EXAMPLE_RENDERING_SCENE_MAX_LIGHTS 2048

#define EXAMPLE_CLUSTERING_LPC 64 // Lights Per Cluster
#define EXAMPLE_CLUSTERING_NUM_X 16
#define EXAMPLE_CLUSTERING_NUM_Y 9
#define EXAMPLE_CLUSTERING_NUM_Z 32
#define EXAMPLE_CLUSTERING_NUM_ALL (EXAMPLE_CLUSTERING_NUM_X * EXAMPLE_CLUSTERING_NUM_Y * EXAMPLE_CLUSTERING_NUM_Z)

#define EXAMPLE_PLCS_TPL 8192 // Triangles Per Light
#define EXAMPLE_PLCS_ITEMS_NUM (EXAMPLE_PLCS_TPL * EXAMPLE_RENDERING_SCENE_MAX_LIGHTS)

struct FVertex
{
    vec3 Location;
    float Padding;
};

struct FGeometryInfo
{
    uint32 IndexCount;
    uint32 IndexOffset;
    int32  VertexOffset;
    uint32 Padding;
};

struct FSceneStaticMesh
{
    mat4 Transform;
    FGeometryInfo GeometryInfo;
};

struct FSceneLight
{
    mat4 Transform;
    vec4 ColorAndRadius;
};

layout(set = 0, binding = 0, std140) uniform FFrameData
{
    mat4 CameraView;
    mat4 CameraProj;
    mat4 CameraViewProj;
    mat4 CameraInvProj;
    mat4 CameraInvViewProj;
    vec4 CameraFrustumPlanes[6];

    vec4 CameraLocation;
    vec4 CameraDirection;

    vec2 CameraNearFarPlane;

    vec2 ScreenSize;
    vec2 ScreenInvSize;

    float Time;
    float DeltaTime;
} FrameData;

layout(set = 0, binding = 1, std430) readonly buffer FScene
{
    FSceneStaticMesh StaticMeshes[EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES];
    FSceneLight Lights[EXAMPLE_RENDERING_SCENE_MAX_LIGHTS];
} Scene;

layout(set = 0, binding = 2, std430) readonly buffer FMegaVertexBuffer {
    FVertex Vertices[];
} MegaVertexBuffer;

layout(set = 0, binding = 3, std430) readonly buffer FMegaIndexBuffer { 
    uint32 Indices[]; 
} MegaIndexBuffer;

/**
layout(buffer_reference, buffer_reference_align = 4, std430) readonly buffer FVertexBuffer
{
    FVertex Vertices[];
};

layout(buffer_reference, buffer_reference_align = 4, std430) readonly buffer FIndexBuffer
{
    uint32 Indices[];
};
*/
