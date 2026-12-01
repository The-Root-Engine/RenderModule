// Root Engine / Render Module

// Include it first!
// #include "Common.rsh"

struct FPlcsItem
{
    uint32 MeshID;
    uint32 PrimitiveID;
};

bool PLCS_IntersectTriangleSphere(in vec3 InSphereCenter, in float InSphereRadius, in vec3 InA, in vec3 InB, in vec3 InC) 
{
    // Fast method....
    
    float SphereRadiusSquare = InSphereRadius * InSphereRadius;
    
    float DistA = dot(InSphereCenter - InA, InSphereCenter - InA);
    float DistB = dot(InSphereCenter - InB, InSphereCenter - InB);
    float DistC = dot(InSphereCenter - InC, InSphereCenter - InC);
    
    return (DistA <= SphereRadiusSquare || DistB <= SphereRadiusSquare || DistC <= SphereRadiusSquare);
}
