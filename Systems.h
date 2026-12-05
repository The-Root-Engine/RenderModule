// Root Engine / Render Module

#pragma once

#include "../Components.h"
#include "../Kernel/ArchetypeArray.h"

#include "Components.h"
#include "Structures.h"

static std::function<void()> GTest1;
static std::function<void()> GTest2;
static std::function<void()> GTest3;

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
        
        const uint32 End = FMath::Min<uint32>(InStartIndex + InCount, EXAMPLE_RENDERING_SCENE_MAX_STATIC_MESHES);
        for(uint32 i = InStartIndex; i < End; ++i)
        {
            GScenePtr->StaticMeshes[i].Transform = Transforms[i].ToMatrix();
            GScenePtr->StaticMeshes[i].GeometryInfo = StaticMeshes[i].GeometryInfo;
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
        const CPointLight* CPointLights = ArchetypeItem.GetColumn<CPointLight>();
        
        const uint32 End = FMath::Min<uint32>(InStartIndex + InCount, EXAMPLE_RENDERING_SCENE_MAX_LIGHTS);
        for(uint32 i = InStartIndex; i < End; ++i)
        {
            GScenePtr->Lights[i].Transform = Transforms[i].ToMatrix();
            GScenePtr->Lights[i].ColorAndRadius = glm::vec4(CPointLights[i].ColorR, CPointLights[i].ColorG, CPointLights[i].ColorB, CPointLights[i].Radius);
        }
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
    // After | SRenderModulePrepareStaticMeshes, SRenderModulePreparePointLights, SRenderModulePrepareCommands

public:
    static inline FSystemIndex SystemRegistryIndex = -1;
    
    static void Execute(const FArchetypeIndex InArchetypeIndex, const uint32 InStartIndex, const uint32 InCount)
    {
        GTest3();
    }
};
