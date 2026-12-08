// Root Engine / Render Module

#pragma once

struct CStaticMesh
{
    static inline uint32 ComponentRegistryIndex = -1;
    
    FGeometryInfo GeometryInfo;
};

struct CPointLight
{
    static inline uint32 ComponentRegistryIndex = -1;
    
    float ColorR = 1.f;
    float ColorG = 0.f;
    float ColorB = 0.f;
    float Radius = 10.f;
};

struct CCamera
{
    static inline uint32 ComponentRegistryIndex = -1;
};
