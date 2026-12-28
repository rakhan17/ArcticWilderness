#include "ArcticSnowTrail.h"

#include "ProceduralMeshComponent.h"

AArcticSnowTrail::AArcticSnowTrail()
{
    PrimaryActorTick.bCanEverTick = false;
    TrailMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("DisplacedSnow"));
    SetRootComponent(TrailMesh);
    TrailMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TrailMesh->SetGenerateOverlapEvents(false);
    TrailMesh->SetCastShadow(false);
}

void AArcticSnowTrail::BeginPlay()
{
    Super::BeginPlay();
    BuildTrail();
}

void AArcticSnowTrail::BuildTrail()
{
    constexpr int32 LengthSegments = 8;
    constexpr int32 WidthSegments = 12;
    constexpr float HalfLength = 105.0f;
    constexpr float HalfWidth = 34.0f;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    Vertices.Reserve((LengthSegments + 1) * (WidthSegments + 1));
    for (int32 Y = 0; Y <= LengthSegments; ++Y)
    {
        const float V = static_cast<float>(Y) / LengthSegments;
        const float Longitudinal = (V - 0.5f) * HalfLength * 2.0f;
        for (int32 X = 0; X <= WidthSegments; ++X)
        {
            const float U = static_cast<float>(X) / WidthSegments;
            const float Across = (U - 0.5f) * HalfWidth * 2.0f;
            const float SideDistance = FMath::Abs(Across) / HalfWidth;
            const float Trough = -3.6f * FMath::Exp(-FMath::Square(Across / 13.0f));
            const float Berm = 2.4f * FMath::Exp(-FMath::Square((SideDistance - 0.62f) / 0.17f));
            const float SoftNoise = FMath::Sin(Longitudinal * 0.045f + Across * 0.035f) * 0.28f;
            const float Height = Trough + Berm + SoftNoise;

            Vertices.Add(FVector(Across, Longitudinal, Height));
            Normals.Add(FVector::UpVector);
            UVs.Add(FVector2D(U, V));
            const float Shade = FMath::Clamp(0.78f + Height * 0.025f, 0.68f, 0.88f);
            Colors.Add(FLinearColor(Shade, Shade + 0.045f, Shade + 0.065f, 1.0f));
        }
    }

    for (int32 Y = 0; Y < LengthSegments; ++Y)
    {
        for (int32 X = 0; X < WidthSegments; ++X)
        {
            const int32 A = Y * (WidthSegments + 1) + X;
            const int32 B = A + 1;
            const int32 C = A + WidthSegments + 1;
            const int32 D = C + 1;
            Triangles.Append({A, C, B, B, C, D});
        }
    }

    TrailMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
}
