// Root Engine / Render Module

#pragma once

#include "../Components.h"
#include "../Kernel/ArchetypeArray.h"

#include "Components.h"
#include "Structures.h"

// TODO: Temp
static float GTime = 0.f;
static float GDeltaTime = 0.f;

static std::function<void()> GTest1;
static std::function<void()> GTest2;
static std::function<void()> GTest3;

alignas(64) volatile static inline int32 GSceneStaticMeshesNum = 0;
alignas(64) volatile static inline int32 GScenePointLightsNum  = 0;

struct SRenderModuleFrameBegin
{
    // Read  | -
    // Write | -
    // After | -

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        GTest1();
        FPlatformAtomics::StoreRelease(&GSceneStaticMeshesNum, 0);
        FPlatformAtomics::StoreRelease(&GScenePointLightsNum,  0);
    }
};

struct SRenderModulePrepareStaticMeshes
{
    // Read  | CTransform, CStaticMesh
    // Write | -

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        FArchetypeArrayItem& ArchetypeItem = GArchetypeArray::Items[InArchetypeIndex];
        const CTransform* Transforms = ArchetypeItem.GetColumn<CTransform>();
        const CStaticMesh* StaticMeshes = ArchetypeItem.GetColumn<CStaticMesh>();
        
        int32 WriteStart  = FPlatformAtomics::LoadAcquire(&GSceneStaticMeshesNum);
        int32 ActualCount = 0;
        
        while(true)
        {
            if(WriteStart >= static_cast<int32>(EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES))
            {
                return;
            }
            
            ActualCount = FMath::Min<int32>(static_cast<int32>(InCount), static_cast<int32>(EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES) - WriteStart);
            const int32 Prev = FPlatformAtomics::CompareExchange(&GSceneStaticMeshesNum, WriteStart + ActualCount, WriteStart);
            if(Prev == WriteStart)
            {
                break;
            }
            WriteStart = Prev;
        }
        
        for(int32 i = 0; i < ActualCount; ++i)
        {
            const uint32 SrcIndex = InStartIndex + static_cast<uint32>(i);
            const uint32 DstIndex = static_cast<uint32>(WriteStart + i);
            
            GScenePtr->StaticMeshes[DstIndex].Transform    = Transforms[SrcIndex].ToMatrix();
            GScenePtr->StaticMeshes[DstIndex].GeometryInfo = StaticMeshes[SrcIndex].GeometryInfo;
        }
    }
};

struct SRenderModulePreparePointLights
{
    // Read  | CTransform, CPointLight
    // Write | -

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        FArchetypeArrayItem& ArchetypeItem = GArchetypeArray::Items[InArchetypeIndex];
        const CTransform* Transforms = ArchetypeItem.GetColumn<CTransform>();
        const CPointLight* PointLights = ArchetypeItem.GetColumn<CPointLight>();
        
        int32 WriteStart  = FPlatformAtomics::LoadAcquire(&GScenePointLightsNum);
        int32 ActualCount = 0;
        
        while(true)
        {
            if(WriteStart >= static_cast<int32>(EXAMPLE_RENDERING_SCENE_MAX_LIGHTS))
            {
                return;
            }
            
            ActualCount = FMath::Min<int32>(static_cast<int32>(InCount), static_cast<int32>(EXAMPLE_RENDERING_SCENE_MAX_LIGHTS) - WriteStart);
            const int32 Prev = FPlatformAtomics::CompareExchange(&GScenePointLightsNum, WriteStart + ActualCount, WriteStart);
            if(Prev == WriteStart)
            {
                break;
            }
            WriteStart = Prev;
        }
        
        for(int32 i = 0; i < ActualCount; ++i)
        {
            const uint32 SrcIndex = InStartIndex + static_cast<uint32>(i);
            const uint32 DstIndex = static_cast<uint32>(WriteStart + i);
            
            GScenePtr->Lights[DstIndex].Transform      = Transforms[SrcIndex].ToMatrix();
            GScenePtr->Lights[DstIndex].ColorAndRadius = glm::vec4(PointLights[SrcIndex].ColorR, PointLights[SrcIndex].ColorG, PointLights[SrcIndex].ColorB, PointLights[SrcIndex].Radius);
        }
    }
};

struct SRenderModulePrepareFrameData
{
    // Read  | CTransform, CCamera
    // Write | -

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        FArchetypeArrayItem& ArchetypeItem = GArchetypeArray::Items[InArchetypeIndex];
        const CTransform* Transforms = ArchetypeItem.GetColumn<CTransform>();
        const CTransform& Transform = Transforms[InStartIndex];
        
        // CAMERA
        GFrameDataPtr->ScreenSize = glm::vec2(WINDOW_WIDTH, WINDOW_HEIGHT);
        GFrameDataPtr->ScreenInvSize = 1.f / GFrameDataPtr->ScreenSize;
        
        GFrameDataPtr->CameraNearFarPlane.x = 0.1f;
        GFrameDataPtr->CameraNearFarPlane.y = 200.0f;
        GFrameDataPtr->CameraProj = glm::perspective(
            glm::radians(60.0f),
            static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT),
            GFrameDataPtr->CameraNearFarPlane.x,
            GFrameDataPtr->CameraNearFarPlane.y
        );
        
        GFrameDataPtr->CameraLocation = glm::vec4(Transform.Location, 1.f);
        
        const glm::mat4 T = glm::translate(glm::mat4(1.0f), Transform.Location);
        const glm::mat4 R = glm::eulerAngleYXZ(
            glm::radians(Transform.Rotation.y),
            glm::radians(Transform.Rotation.x),
            glm::radians(Transform.Rotation.z)
        );
        GFrameDataPtr->CameraView = glm::inverse(T * R);
        
        GFrameDataPtr->CameraViewProj = GFrameDataPtr->CameraProj * GFrameDataPtr->CameraView;
        GFrameDataPtr->CameraInvProj = glm::inverse(GFrameDataPtr->CameraProj);
        GFrameDataPtr->CameraInvViewProj = glm::inverse(GFrameDataPtr->CameraViewProj);
        
        const glm::mat4 VP = glm::transpose(GFrameDataPtr->CameraViewProj);
        GFrameDataPtr->CameraFrustumPlanes[0] = VP[3] + VP[0]; // Left
        GFrameDataPtr->CameraFrustumPlanes[1] = VP[3] - VP[0]; // Right
        GFrameDataPtr->CameraFrustumPlanes[2] = VP[3] + VP[1]; // Bottom
        GFrameDataPtr->CameraFrustumPlanes[3] = VP[3] - VP[1]; // Top
        GFrameDataPtr->CameraFrustumPlanes[4] = VP[3] - VP[2]; // Near
        GFrameDataPtr->CameraFrustumPlanes[5] = VP[2];         // Far
        
        for(auto& FrustumPlane : GFrameDataPtr->CameraFrustumPlanes)
            FrustumPlane /= glm::length(glm::vec3(FrustumPlane));
        
        // OTHER
        GFrameDataPtr->Time = GTime;
        GFrameDataPtr->DeltaTime = GDeltaTime;
    }
};

struct SRenderModulePrepareCommands
{
    // Read  | -
    // Write | -
    // After | -

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        GTest2();
    }
};

struct SRenderModuleFrameEnd
{
    // Read  | -
    // Write | -
    // After |
    //          SRenderModulePrepareStaticMeshes,
    //          SRenderModulePreparePointLights,
    //          SRenderModulePrepareCommands,
    //          SRenderModulePrepareFrameData

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        GTest3();
    }
};
