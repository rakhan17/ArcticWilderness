#include "ArcticFootprint.h"

#include "ProceduralMeshComponent.h"

AArcticFootprint::AArcticFootprint()
{
    PrimaryActorTick.bCanEverTick = false;
    ImprintMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("SnowImprint"));
    SetRootComponent(ImprintMesh);
    ImprintMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ImprintMesh->SetCastShadow(false);
}

void AArcticFootprint::BeginPlay()
{
    Super::BeginPlay();
    BuildImprint();
}


void AArcticFootprint::BuildImprint()
{
    constexpr int32 Segments = 16;
    constexpr int32 Rings = 4;
    constexpr float Length = 68.0f;
    constexpr float Width = 38.0f;
    // A deep sole, compressed transition, raised powder lip, and soft outer edge.
    const float RingScale[Rings] = { 0.48f, 0.82f, 1.0f, 1.18f };
    const float RingHeight[Rings] = { -2.8f, -1.5f, 0.35f, 1.45f };
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    for (int32 Ring = 0; Ring < Rings; ++Ring)
    {
        for (int32 Index = 0; Index < Segments; ++Index)
        {
            const float Angle = 2.0f * PI * static_cast<float>(Index) / Segments;
            const float X = FMath::Cos(Angle) * Width * 0.5f * RingScale[Ring];
            const float Y = FMath::Sin(Angle) * Length * 0.5f * RingScale[Ring];
            Vertices.Add(FVector(X, Y, RingHeight[Ring]));
            Normals.Add(FVector::UpVector);
            UVs.Add(FVector2D(0.5f + X / Width, 0.5f + Y / Length));
            const float Shade = Ring == 3 ? 0.72f : (Ring == 0 ? 0.43f : (Ring == 1 ? 0.51f : 0.62f));
            Colors.Add(FLinearColor(Shade, Shade + 0.075f, Shade + 0.11f, 1.0f));
        }
    }
    for (int32 Ring = 0; Ring < Rings - 1; ++Ring)
    {
        for (int32 Index = 0; Index < Segments; ++Index)
        {
            const int32 Next = (Index + 1) % Segments;
            const int32 A = Ring * Segments + Index;
            const int32 B = Ring * Segments + Next;
            const int32 C = (Ring + 1) * Segments + Index;
            const int32 D = (Ring + 1) * Segments + Next;
            Triangles.Add(A); Triangles.Add(C); Triangles.Add(B);
            Triangles.Add(B); Triangles.Add(C); Triangles.Add(D);
        }
    }
    ImprintMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
}
