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
    constexpr int32 Segments = 12;
    constexpr float Length = 62.0f;
    constexpr float Width = 34.0f;
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    Vertices.Reserve(Segments + 1);
    Normals.Reserve(Segments + 1);
    UVs.Reserve(Segments + 1);
    Colors.Reserve(Segments + 1);

    Vertices.Add(FVector(0.0f, 0.0f, 0.8f));
    Normals.Add(FVector::UpVector);
    UVs.Add(FVector2D(0.5f, 0.5f));
    Colors.Add(FLinearColor(0.43f, 0.52f, 0.56f, 1.0f));

    for (int32 Index = 0; Index < Segments; ++Index)
    {
        const float Angle = 2.0f * PI * static_cast<float>(Index) / static_cast<float>(Segments);
        const float X = FMath::Cos(Angle) * Width * 0.5f;
        const float Y = FMath::Sin(Angle) * Length * 0.5f;
        Vertices.Add(FVector(X, Y, 0.0f));
        Normals.Add(FVector::UpVector);
        UVs.Add(FVector2D(0.5f + X / Width, 0.5f + Y / Length));
        Colors.Add(FLinearColor(0.78f, 0.84f, 0.87f, 1.0f));
    }

    for (int32 Index = 0; Index < Segments; ++Index)
    {
        Triangles.Add(0);
        Triangles.Add(1 + Index);
        Triangles.Add(1 + ((Index + 1) % Segments));
    }

    ImprintMesh->CreateMeshSection_LinearColor(
        0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
}
