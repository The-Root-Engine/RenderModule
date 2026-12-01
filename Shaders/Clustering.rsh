// Root Engine / Render Module

// Include it first!
// #include "Common.rsh"

#define FCluster uvec3

FCluster Clustering_Index2Cluster(in uint InIndex)
{
    return FCluster
    (
        InIndex % EXAMPLE_CLUSTERING_NUM_X,
        (InIndex / EXAMPLE_CLUSTERING_NUM_X) % EXAMPLE_CLUSTERING_NUM_Y,
        InIndex / (EXAMPLE_CLUSTERING_NUM_X * EXAMPLE_CLUSTERING_NUM_Y)
    );
}

uint Clustering_Cluster2Index(in FCluster InCluster)
{
    return InCluster.x + (InCluster.y * EXAMPLE_CLUSTERING_NUM_X) + (InCluster.z * EXAMPLE_CLUSTERING_NUM_X * EXAMPLE_CLUSTERING_NUM_Y);
}

vec3 Clustering_World2View(in vec3 InWorldLocation)
{
    vec4 ViewPos = FrameData.CameraView * vec4(InWorldLocation, 1.0);
    return ViewPos.xyz / ViewPos.w;
}

vec3 Clustering_NDC2View(in vec3 InNdcLocation)
{
    vec4 ViewPos = FrameData.CameraInvProj * vec4(InNdcLocation, 1.0);
    return ViewPos.xyz / ViewPos.w;
}

void Clustering_ClusterZ2ViewZRange(in uint InClusterZ, out float OutViewZNear, out float OutViewZFar)
{
    float CameraNear = FrameData.CameraNearFarPlane.x;
    float CameraFar  = FrameData.CameraNearFarPlane.y;
    
    OutViewZNear = -CameraNear * pow(CameraFar / CameraNear, float(InClusterZ + 0) / float(EXAMPLE_CLUSTERING_NUM_Z));
    OutViewZFar  = -CameraNear * pow(CameraFar / CameraNear, float(InClusterZ + 1) / float(EXAMPLE_CLUSTERING_NUM_Z));
}

void Clustering_Cluster2ViewAABB(in FCluster InCluster, out vec3 OutMinAABB, out vec3 OutMaxAABB)
{
    float NdcMinX =  (-1.0 + float(InCluster.x + 0) * (2.0 / float(EXAMPLE_CLUSTERING_NUM_X)));
    float NdcMaxX =  (-1.0 + float(InCluster.x + 1) * (2.0 / float(EXAMPLE_CLUSTERING_NUM_X)));
    // I'm fucked Vulkan's -Y!!!
    float NdcMinY = -(-1.0 + float(InCluster.y + 0) * (2.0 / float(EXAMPLE_CLUSTERING_NUM_Y)));
    float NdcMaxY = -(-1.0 + float(InCluster.y + 1) * (2.0 / float(EXAMPLE_CLUSTERING_NUM_Y)));
    
    float ViewZNear;
    float ViewZFar;
    Clustering_ClusterZ2ViewZRange(InCluster.z, ViewZNear, ViewZFar);
    
    vec3 RayMinXMinY = Clustering_NDC2View(vec3(NdcMinX, NdcMinY, 1.0));
    vec3 RayMaxXMinY = Clustering_NDC2View(vec3(NdcMaxX, NdcMinY, 1.0));
    vec3 RayMinXMaxY = Clustering_NDC2View(vec3(NdcMinX, NdcMaxY, 1.0));
    vec3 RayMaxXMaxY = Clustering_NDC2View(vec3(NdcMaxX, NdcMaxY, 1.0));
    
    vec3 BoxCorners[8];
    BoxCorners[0] = RayMinXMinY * (ViewZNear / RayMinXMinY.z);
    BoxCorners[1] = RayMaxXMinY * (ViewZNear / RayMaxXMinY.z);
    BoxCorners[2] = RayMinXMaxY * (ViewZNear / RayMinXMaxY.z);
    BoxCorners[3] = RayMaxXMaxY * (ViewZNear / RayMaxXMaxY.z);
    
    BoxCorners[4] = RayMinXMinY * (ViewZFar  / RayMinXMinY.z);
    BoxCorners[5] = RayMaxXMinY * (ViewZFar  / RayMaxXMinY.z);
    BoxCorners[6] = RayMinXMaxY * (ViewZFar  / RayMinXMaxY.z);
    BoxCorners[7] = RayMaxXMaxY * (ViewZFar  / RayMaxXMaxY.z);
    
    OutMinAABB = BoxCorners[0];
    OutMaxAABB = BoxCorners[0];
    
    for(int i = 1; i < 8; ++i)
    {
        OutMinAABB = min(OutMinAABB, BoxCorners[i]);
        OutMaxAABB = max(OutMaxAABB, BoxCorners[i]);
    }
}

FCluster Clustering_GetClusterIndex(in vec3 InWorldLocation, in vec2 InPixelCoord)
{
    float CameraNear = FrameData.CameraNearFarPlane.x;
    float CameraFar  = FrameData.CameraNearFarPlane.y;
    
    vec4 ViewPos4 = FrameData.CameraView * vec4(InWorldLocation, 1.0);
    float ViewZ = max(-(ViewPos4.z / ViewPos4.w), CameraNear);
    
    float ScaleZ = float(EXAMPLE_CLUSTERING_NUM_Z) / (log(CameraFar) - log(CameraNear));
    float BiasZ  = -log(CameraNear) * ScaleZ;
    
    FCluster Result;
    Result.xy = uvec2(InPixelCoord.xy / FrameData.ScreenSize * vec2(EXAMPLE_CLUSTERING_NUM_X, EXAMPLE_CLUSTERING_NUM_Y));
    Result.z = clamp(int(log(ViewZ) * ScaleZ + BiasZ), 0, int(EXAMPLE_CLUSTERING_NUM_Z) - 1);
    
    return Result;
}
