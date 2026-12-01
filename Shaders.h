// Root Engine / Render Module

#pragma once

#include "../Erolyssa/ErolyssaIncludeVulkan.h"
#include "../Erolyssa/Resources/ErolyssaShader.h"
#include "../Erolyssa/Resources/ErolyssaShaderModule.h"

template<typename Shader>
VkPipelineShaderStageCreateInfo MakeShader(FErolyssaShaderModule& OutErolyssaShaderModule)
{
    OutErolyssaShaderModule.Initialize(Shader::GetSourcePath());
    
    VkPipelineShaderStageCreateInfo Result{};
    Result.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    Result.stage = ToVulkan(Shader::GetType());
    Result.module = OutErolyssaShaderModule;
    Result.pName = Shader::GetFuncName();
    return Result;
}

struct FVisBufferVS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/VisBuffer.vert.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Vertex; }
};

struct FVisBufferFS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/VisBuffer.frag.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Fragment; }
};

struct FMegaShaderVS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/MegaShader.vert.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Vertex; }
};

struct FMegaShaderFS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/MegaShader.frag.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Fragment; }
};

struct FCullingCS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/Culling.comp.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Compute; }
};

struct FClusteringCS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/Clustering.comp.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Compute; }
};

struct FPlcsCS : FErolyssaShader
{
    
public:
    static constexpr const char* GetSourcePath() { return "../Binaries/PLCS.comp.spv"; }
    static constexpr const char* GetFuncName() { return "main"; }
    static constexpr EErolyssaShaderType GetType() { return EErolyssaShaderType::Compute; }
};
