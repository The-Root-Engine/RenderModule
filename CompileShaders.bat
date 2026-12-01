@echo off
setlocal enabledelayedexpansion

set GLSLC="C:\Dev\VulkanSDK\1.4.341.1\Bin\glslc.exe"
set SHADER_SRC=Shaders
set SHADER_DST=../../Binaries

echo [Erolyssa] Cleaning old shaders...
if exist "%SHADER_DST%\*.spv" del /q "%SHADER_DST%\*.spv"

:: echo [Erolyssa] Starting default shader compilation...
:: for %%f in ("%SHADER_SRC%\*.vert" "%SHADER_SRC%\*.frag" "%SHADER_SRC%\*.comp") do (
::     echo Compiling: %%f ^> %SHADER_DST%\%%~nf%%~xf.spv
::     %GLSLC% "%%f" -o "%SHADER_DST%\%%~nf%%~xf.spv"
::     if !errorlevel! neq 0 ( echo [Error] Failed to compile: "%%f.spv" )
:: )

echo [Erolyssa] Starting Root Engine shader compilation...
for %%f in ("%SHADER_SRC%\*.rsf") do (
    findstr /m "SHADER_VERTEX" "%%f" >nul
    if !errorlevel! equ 0 (
        echo Compiling ^(Vertex^): %%f ^> %SHADER_DST%\%%~nf.vert.spv
        %GLSLC% -fshader-stage=vertex -DMainVS=main -DSHADER_VERTEX "%%f" -o "%SHADER_DST%\%%~nf.vert.spv"
        if !errorlevel! neq 0 ( echo [Error] Failed to compile ^(Vertex^): %%~nf.vert.spv )
    )
    
    findstr /m "SHADER_FRAGMENT" "%%f" >nul
    if !errorlevel! equ 0 (
        echo Compiling ^(Fragment^): %%f ^> %SHADER_DST%\%%~nf.frag.spv
        %GLSLC% -fshader-stage=fragment -DMainFS=main -DSHADER_FRAGMENT "%%f" -o "%SHADER_DST%\%%~nf.frag.spv"
        if !errorlevel! neq 0 ( echo [Error] Failed to compile ^(Fragment^): %%~nf.frag.spv )
    )
    
    findstr /m "SHADER_COMPUTE" "%%f" >nul
    if !errorlevel! equ 0 (
        echo Compiling ^(Compute^): %%f ^> %SHADER_DST%\%%~nf.comp.spv
        %GLSLC% -fshader-stage=compute -DMainCS=main -DSHADER_COMPUTE "%%f" -o "%SHADER_DST%\%%~nf.comp.spv"
        if !errorlevel! neq 0 ( echo [Error] Failed to compile ^(Compute^): %%~nf.comp.spv )
    )
)

echo [Erolyssa] Compilation finished.
:: pause
