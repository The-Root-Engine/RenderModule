// Root Engine / Render Module

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

#define WINDOW_WIDTH  1280
#define WINDOW_HEIGHT 720

#define EXAMPLE_RENDERING_DRAWS_MAX 2048
#define EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES 1024
#define EXAMPLE_RENDERING_SCENE_MAX_LIGHTS 2048

#define EXAMPLE_CLUSTERING_LPC 64 // Lights Per Cluster
#define EXAMPLE_CLUSTERING_NUM_X 16
#define EXAMPLE_CLUSTERING_NUM_Y 9
#define EXAMPLE_CLUSTERING_NUM_Z 32
#define EXAMPLE_CLUSTERING_NUM_ALL (EXAMPLE_CLUSTERING_NUM_X * EXAMPLE_CLUSTERING_NUM_Y * EXAMPLE_CLUSTERING_NUM_Z)

#define EXAMPLE_PLCS_TPL 8192 // Triangles Per Light
#define EXAMPLE_PLCS_ITEMS_NUM (EXAMPLE_CLUSTERING_LPC * EXAMPLE_RENDERING_SCENE_MAX_LIGHTS)

struct alignas(16) FFrameData
{
    glm::mat4 CameraView;
    glm::mat4 CameraProj;
    glm::mat4 CameraViewProj;
    glm::mat4 CameraInvProj;
    glm::mat4 CameraInvViewProj;
    glm::vec4 CameraFrustumPlanes[6];
    
    glm::vec4 CameraLocation;
    glm::vec4 CameraDirection;
    
    glm::vec2 CameraNearFarPlane;
    
    glm::vec2 ScreenSize;
    
    glm::vec2 ScreenInvSize;
    
    float Time;
    float DeltaTime;
};

struct alignas(16) FVertex
{
    glm::vec3 Location;
};

struct FPlcsItem
{
    uint32 MeshID = 0;
    uint32 PrimitiveID = 0;
};

struct alignas(16) FGeometryInfo
{
    uint32 IndexCount   = 0;
    uint32 IndexOffset  = 0;
    int32  VertexOffset = 0;
    uint32 Padding      = 0;
};

struct alignas(16) FSceneStaticMesh
{
    glm::mat4 Transform;
    FGeometryInfo GeometryInfo;
};

struct alignas(16) FSceneLight
{
    glm::mat4 Transform;
    glm::vec4 ColorAndRadius;
};

struct FScene
{
    FSceneStaticMesh StaticMeshes[EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES];
    FSceneLight Lights[EXAMPLE_RENDERING_SCENE_MAX_LIGHTS];
};

class FGeometryAtrium
{
    
public:
    FGeometryAtrium(const FErolyssaDevice& InDevice, uint32 MaxVertices = 5'000'000, uint32 MaxIndices = 10'000'000)
    :   VertexBuffer(InDevice, MaxVertices * sizeof(FVertex), EErolyssaBufferUsage::Storage | EErolyssaBufferUsage::Vertex, EErolyssaMemoryProperty::DeviceLocal | EErolyssaMemoryProperty::HostVisible),
        IndexBuffer (InDevice, MaxIndices  * sizeof(uint32 ), EErolyssaBufferUsage::Storage | EErolyssaBufferUsage::Index , EErolyssaMemoryProperty::DeviceLocal | EErolyssaMemoryProperty::HostVisible)
    {}
    
    FGeometryInfo AppendMesh(const TArray<FVertex>& InVertices, const TArray<uint32>& InIndices)
    {
        FGeometryInfo GeometryInfo;
        GeometryInfo.IndexCount = static_cast<uint32>(InIndices.Num());
        GeometryInfo.VertexOffset = CurrentVertexCount;
        GeometryInfo.IndexOffset = CurrentIndexCount;
        
        VertexBuffer.Upload(InVertices.Data(), InVertices.Num() * sizeof(FVertex), CurrentVertexCount * sizeof(FVertex));
        IndexBuffer .Upload(InIndices .Data(), InIndices .Num() * sizeof(uint32 ), CurrentIndexCount  * sizeof(uint32 ));
        
        CurrentVertexCount += static_cast<uint32>(InVertices.Num());
        CurrentIndexCount  += static_cast<uint32>(InIndices .Num());
        
        return GeometryInfo;
    }
    
    FErolyssaBuffer VertexBuffer;
    FErolyssaBuffer IndexBuffer;

private:
    uint32 CurrentVertexCount = 0;
    uint32 CurrentIndexCount  = 0;
};

static inline FScene* GScenePtr = nullptr;
static inline FFrameData* GFrameDataPtr = nullptr;
