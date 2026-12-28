#include "ArcticTestValley.h"
#include "ArcticWeatherSubsystem.h"
#include "ArcticAudioEnvironment.h"

#include "ProceduralMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/ExponentialHeightFogComponent.h"

namespace ArcticValley
{
    constexpr int32 TerrainQuads = 64;
    constexpr float TerrainSize = 100000.0f; // 1 km
    constexpr float LakeLevel = -420.0f;

    static void AddCone(
        const FVector& Center,
        const float Radius,
        const float Height,
        const int32 Sides,
        const FLinearColor& Color,
        TArray<FVector>& Vertices,
        TArray<int32>& Triangles,
        TArray<FVector>& Normals,
        TArray<FVector2D>& UVs,
        TArray<FLinearColor>& Colors)
    {
        const int32 BaseIndex = Vertices.Num();
        Vertices.Add(Center + FVector(0.0f, 0.0f, Height));
        Normals.Add(FVector::UpVector);
        UVs.Add(FVector2D(0.5f, 1.0f));
        Colors.Add(Color);

        for (int32 Side = 0; Side < Sides; ++Side)
        {
            const float Angle = 2.0f * PI * static_cast<float>(Side) / static_cast<float>(Sides);
            const FVector Offset(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0.0f);
            Vertices.Add(Center + Offset);
            Normals.Add(FVector(Offset.X, Offset.Y, Radius * 0.35f).GetSafeNormal());
            UVs.Add(FVector2D(static_cast<float>(Side) / Sides, 0.0f));
            Colors.Add(Color);
        }

        for (int32 Side = 0; Side < Sides; ++Side)
        {
            const int32 A = BaseIndex + 1 + Side;
            const int32 B = BaseIndex + 1 + ((Side + 1) % Sides);
            Triangles.Add(BaseIndex);
            Triangles.Add(A);
            Triangles.Add(B);
        }
    }

    static void AddCylinder(
        const FVector& Center,
        const float Radius,
        const float Height,
        const int32 Sides,
        const FLinearColor& Color,
        TArray<FVector>& Vertices,
        TArray<int32>& Triangles,
        TArray<FVector>& Normals,
        TArray<FVector2D>& UVs,
        TArray<FLinearColor>& Colors)
    {
        const int32 BaseIndex = Vertices.Num();
        for (int32 Ring = 0; Ring < 2; ++Ring)
        {
            for (int32 Side = 0; Side < Sides; ++Side)
            {
                const float Angle = 2.0f * PI * static_cast<float>(Side) / static_cast<float>(Sides);
                const FVector Radial(FMath::Cos(Angle), FMath::Sin(Angle), 0.0f);
                Vertices.Add(Center + Radial * Radius + FVector(0.0f, 0.0f, Ring * Height));
                Normals.Add(Radial);
                UVs.Add(FVector2D(static_cast<float>(Side) / Sides, static_cast<float>(Ring)));
                Colors.Add(Color);
            }
        }

        for (int32 Side = 0; Side < Sides; ++Side)
        {
            const int32 Next = (Side + 1) % Sides;
            const int32 A = BaseIndex + Side;
            const int32 B = BaseIndex + Next;
            const int32 C = BaseIndex + Sides + Next;
            const int32 D = BaseIndex + Sides + Side;
            Triangles.Add(A);
            Triangles.Add(B);
            Triangles.Add(C);
            Triangles.Add(A);
            Triangles.Add(C);
            Triangles.Add(D);
        }
    }
}

AArcticTestValley::AArcticTestValley()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickGroup = TG_PostUpdateWork;

    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Terrain"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->bUseAsyncCooking = true;

    LakeMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("FrozenLake"));
    LakeMesh->SetupAttachment(TerrainMesh);
    LakeMesh->bUseAsyncCooking = true;

    IceCrackMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("DynamicIceCracks"));
    IceCrackMesh->SetupAttachment(TerrainMesh);
    IceCrackMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    IceCrackMesh->SetCastShadow(false);
    IceCrackMesh->SetReceivesDecals(false);

    SnowDriftMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("WindFormedSnowDrifts"));
    SnowDriftMesh->SetupAttachment(TerrainMesh);
    SnowDriftMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SnowDriftMesh->SetCastShadow(false);

    FallingTreeSnowMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("FallingTreeSnow"));
    FallingTreeSnowMesh->SetupAttachment(TerrainMesh);
    FallingTreeSnowMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    FallingTreeSnowMesh->SetCastShadow(false);

    SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("PolarSun"));
    SunLight->SetupAttachment(TerrainMesh);
    SunLight->SetMobility(EComponentMobility::Movable);
    SunLight->SetIntensity(32000.0f);
    SunLight->SetLightColor(FLinearColor(0.82f, 0.88f, 1.0f));
    SunLight->SetRelativeRotation(FRotator(-24.0f, -38.0f, 0.0f));

    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("ArcticSkyLight"));
    SkyLight->SetupAttachment(TerrainMesh);
    SkyLight->SetMobility(EComponentMobility::Movable);
    SkyLight->SetIntensity(0.75f);
    SkyLight->bRealTimeCapture = false;

    SkyAtmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
    SkyAtmosphere->SetupAttachment(TerrainMesh);

    HeightFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("PolarHaze"));
    HeightFog->SetupAttachment(TerrainMesh);
    HeightFog->FogDensity = 0.0035f;
    HeightFog->FogHeightFalloff = 0.18f;
    HeightFog->FogInscatteringColor = FLinearColor(0.62f, 0.73f, 0.82f);
}

void AArcticTestValley::BeginPlay()
{
    Super::BeginPlay();
    AudioEnvironment = Cast<AArcticAudioEnvironment>(
        UGameplayStatics::GetActorOfClass(GetWorld(), AArcticAudioEnvironment::StaticClass()));
    BuildTerrain();
    BuildFrozenLake();
    BuildPineForest();
    BuildSnowDrifts();
    SkyLight->RecaptureSky();
}

float AArcticTestValley::SampleHeight(const float X, const float Y) const
{
    const float BroadRidge = FMath::Sin(X * 0.000075f + 0.4f) * 620.0f
        + FMath::Cos(Y * 0.000061f - 0.8f) * 460.0f;
    const float RidgeLine = FMath::Sin((X + Y) * 0.00012f) * 270.0f;
    const float MountainA = 1750.0f * FMath::Exp(-(
        FMath::Square((X - 24500.0f) / 14500.0f)
        + FMath::Square((Y - 26500.0f) / 19000.0f)));
    const float MountainB = 1250.0f * FMath::Exp(-(
        FMath::Square((X + 30500.0f) / 17000.0f)
        + FMath::Square((Y + 19000.0f) / 14500.0f)));
    const float ValleyBasin = -360.0f * FMath::Exp(-(
        FMath::Square((X + 5000.0f) / 25000.0f)
        + FMath::Square((Y + 6000.0f) / 22000.0f)));

    return BroadRidge + RidgeLine + MountainA + MountainB + ValleyBasin - 180.0f;
}

void AArcticTestValley::BuildTerrain()
{
    using namespace ArcticValley;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    const int32 VerticesPerSide = TerrainQuads + 1;
    const float Step = TerrainSize / TerrainQuads;
    const float HalfSize = TerrainSize * 0.5f;
    Vertices.Reserve(VerticesPerSide * VerticesPerSide);
    Normals.Reserve(VerticesPerSide * VerticesPerSide);
    UVs.Reserve(VerticesPerSide * VerticesPerSide);
    Colors.Reserve(VerticesPerSide * VerticesPerSide);
    Triangles.Reserve(TerrainQuads * TerrainQuads * 6);

    for (int32 Y = 0; Y < VerticesPerSide; ++Y)
    {
        for (int32 X = 0; X < VerticesPerSide; ++X)
        {
            const float LocalX = -HalfSize + X * Step;
            const float LocalY = -HalfSize + Y * Step;
            const float Height = SampleHeight(LocalX, LocalY);
            const float SlopeX = SampleHeight(LocalX + 100.0f, LocalY) - SampleHeight(LocalX - 100.0f, LocalY);
            const float SlopeY = SampleHeight(LocalX, LocalY + 100.0f) - SampleHeight(LocalX, LocalY - 100.0f);

            Vertices.Add(FVector(LocalX, LocalY, Height));
            Normals.Add(FVector(-SlopeX, -SlopeY, 200.0f).GetSafeNormal());
            UVs.Add(FVector2D(static_cast<float>(X) / TerrainQuads, static_cast<float>(Y) / TerrainQuads));

            const float HeightBlend = FMath::Clamp((Height + 300.0f) / 2200.0f, 0.0f, 1.0f);
            Colors.Add(FLinearColor::LerpUsingHSV(
                FLinearColor(0.38f, 0.43f, 0.44f, 1.0f),
                FLinearColor(0.78f, 0.83f, 0.85f, 1.0f),
                HeightBlend));
        }
    }

    for (int32 Y = 0; Y < TerrainQuads; ++Y)
    {
        for (int32 X = 0; X < TerrainQuads; ++X)
        {
            const int32 A = Y * VerticesPerSide + X;
            const int32 B = A + 1;
            const int32 C = A + VerticesPerSide;
            const int32 D = C + 1;
            Triangles.Add(A);
            Triangles.Add(B);
            Triangles.Add(C);
            Triangles.Add(B);
            Triangles.Add(D);
            Triangles.Add(C);
        }
    }

    TerrainMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, true);
}

void AArcticTestValley::BuildFrozenLake()
{
    using namespace ArcticValley;

    const float HalfLake = 11200.0f;
    const float CenterX = -11500.0f;
    const float CenterY = -13500.0f;
    const float Z = LakeLevel;

    TArray<FVector> Vertices = {
        FVector(CenterX - HalfLake, CenterY - HalfLake, Z),
        FVector(CenterX + HalfLake, CenterY - HalfLake, Z),
        FVector(CenterX - HalfLake, CenterY + HalfLake, Z),
        FVector(CenterX + HalfLake, CenterY + HalfLake, Z)
    };
    TArray<int32> Triangles = { 0, 1, 2, 2, 1, 3 };
    TArray<FVector> Normals;
    Normals.Init(FVector::UpVector, 4);
    TArray<FVector2D> UVs = {
        FVector2D(0.0f, 0.0f), FVector2D(1.0f, 0.0f),
        FVector2D(0.0f, 1.0f), FVector2D(1.0f, 1.0f)
    };
    TArray<FLinearColor> Colors;
    Colors.Init(FLinearColor(0.56f, 0.72f, 0.78f, 1.0f), 4);

    LakeMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, true);
}


void AArcticTestValley::UpdateIceCracks(
    const float DeltaSeconds,
    const APawn* PlayerPawn,
    const float AirTemperatureC)
{
    // This is an illustrative surface estimate, not a structural ice-safety calculation.
    EstimatedIceThicknessCm = FMath::Clamp(62.0f - (AirTemperatureC + 18.0f) * 1.45f, 8.0f, 100.0f);

    IceCrackCooldown = FMath::Max(0.0f, IceCrackCooldown - DeltaSeconds);
    if (!PlayerPawn || !LakeMesh)
    {
        return;
    }

    const FVector LocalPlayer = LakeMesh->GetComponentTransform()
        .InverseTransformPosition(PlayerPawn->GetActorLocation());
    constexpr float HalfLake = 11200.0f;
    const bool bOnLake = FMath::Abs(LocalPlayer.X + 11500.0f) < HalfLake - 350.0f
        && FMath::Abs(LocalPlayer.Y + 13500.0f) < HalfLake - 350.0f
        && LocalPlayer.Z > -520.0f && LocalPlayer.Z < 150.0f;

    if (!bOnLake)
    {
        IceStressAccumulator = 0.0f;
        return;
    }

    const float Speed = PlayerPawn->GetVelocity().Size2D();
    const float TemperatureStress = FMath::Clamp((AirTemperatureC + 25.0f) / 35.0f, 0.0f, 1.0f);
    const float ThinIceStress = 1.0f - FMath::Clamp(EstimatedIceThicknessCm / 90.0f, 0.0f, 1.0f);
    const float MovementStress = FMath::Clamp(Speed / 360.0f, 0.0f, 1.0f);
    const float Stress = MovementStress * (0.45f + TemperatureStress * 0.30f + ThinIceStress * 0.45f);

    if (Speed > 35.0f)
    {
        IceStressAccumulator += DeltaSeconds * (0.22f + Stress * 0.85f);
    }
    else
    {
        IceStressAccumulator = FMath::Max(0.0f, IceStressAccumulator - DeltaSeconds * 0.16f);
    }

    const float CrackThreshold = FMath::Lerp(2.8f, 1.15f, FMath::Clamp(Stress, 0.0f, 1.0f));
    if (IceStressAccumulator >= CrackThreshold && IceCrackCooldown <= 0.0f && IceCracks.Num() < 64)
    {
        IceStressAccumulator = 0.0f;
        IceCrackCooldown = FMath::Lerp(2.2f, 0.85f, Stress);
        AddIceCrack(LocalPlayer, EstimatedIceThicknessCm);
        RebuildIceCrackMesh();
        const FVector CrackWorldLocation = LakeMesh->GetComponentTransform().TransformPosition(LocalPlayer);
        OnIceCrackGenerated(EstimatedIceThicknessCm, CrackWorldLocation, Stress);
        if (AudioEnvironment.IsValid())
        {
            AudioEnvironment->PlayIceCrack(CrackWorldLocation, Stress);
        }
    }
}

void AArcticTestValley::AddIceCrack(const FVector& LocalStart, const float IceThicknessCm)
{
    const float Thinness = 1.0f - FMath::Clamp(IceThicknessCm / 100.0f, 0.0f, 1.0f);
    const float BaseAngle = FMath::FRandRange(0.0f, 2.0f * PI);
    const int32 SegmentCount = FMath::RandRange(3, 6);

    auto BuildBranch = [&](const FVector& Start, const float InitialAngle, const int32 Count, const float Scale)
    {
        FArcticIceCrack Crack;
        Crack.Width = FMath::Lerp(2.2f, 7.0f, Thinness) * Scale;
        FVector Point(Start.X, Start.Y, -417.6f);
        Crack.Points.Add(Point);
        float Angle = InitialAngle;

        for (int32 Segment = 0; Segment < Count; ++Segment)
        {
            Angle += FMath::FRandRange(-0.48f, 0.48f);
            const float Length = FMath::FRandRange(95.0f, 245.0f) * (0.72f + Thinness * 0.48f);
            Point += FVector(FMath::Cos(Angle) * Length, FMath::Sin(Angle) * Length, 0.0f);
            Point.X = FMath::Clamp(Point.X, -11200.0f, 11200.0f);
            Point.Y = FMath::Clamp(Point.Y, -11200.0f, 11200.0f);
            Crack.Points.Add(Point);
        }

        IceCracks.Add(MoveTemp(Crack));
    };

    const FVector CrackStart(LocalStart.X + 11500.0f, LocalStart.Y + 13500.0f, -417.6f);
    BuildBranch(CrackStart, BaseAngle, SegmentCount, 1.0f);

    if (FMath::FRand() < 0.58f && IceCracks.Num() < 64)
    {
        const float BranchAngle = BaseAngle + FMath::FRandRange(0.65f, 1.65f);
        const FVector BranchStart = CrackStart + FVector(
            FMath::Cos(BaseAngle) * FMath::FRandRange(180.0f, 360.0f),
            FMath::Sin(BaseAngle) * FMath::FRandRange(180.0f, 360.0f), 0.0f);
        BuildBranch(BranchStart, BranchAngle, FMath::RandRange(2, 4), 0.62f);
    }
}

void AArcticTestValley::RebuildIceCrackMesh()
{
    if (!IceCrackMesh)
    {
        return;
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    for (const FArcticIceCrack& Crack : IceCracks)
    {
        for (int32 Index = 0; Index + 1 < Crack.Points.Num(); ++Index)
        {
            const FVector A = Crack.Points[Index];
            const FVector B = Crack.Points[Index + 1];
            const FVector Direction = (B - A).GetSafeNormal2D();
            const FVector Side(-Direction.Y, Direction.X, 0.0f);
            const FVector Offset = Side * Crack.Width;
            const int32 Base = Vertices.Num();

            Vertices.Append({A - Offset, A + Offset, B + Offset, B - Offset});
            Triangles.Append({Base, Base + 2, Base + 1, Base, Base + 3, Base + 2});
            for (int32 VertexIndex = 0; VertexIndex < 4; ++VertexIndex)
            {
                Normals.Add(FVector::UpVector);
                UVs.Add(FVector2D(VertexIndex == 1 || VertexIndex == 2 ? 1.0f : 0.0f,
                    VertexIndex >= 2 ? 1.0f : 0.0f));
                Colors.Add(FLinearColor(0.045f, 0.12f, 0.17f, 0.88f));
            }
        }
    }

    IceCrackMesh->ClearAllMeshSections();
    if (!Vertices.IsEmpty())
    {
        IceCrackMesh->CreateMeshSection_LinearColor(
            0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
    }
}

void AArcticTestValley::BuildPineForest()
{
    using namespace ArcticValley;

    constexpr int32 TreeCount = 145;
    constexpr int32 Sides = 7;

    WindTrees.Reset();
    TreeSwayPhases.Reset();
    TreeSwayResponses.Reset();
    TreeHeights.Reset();

    for (int32 Index = 0; Index < TreeCount; ++Index)
    {
        const float Angle = Index * 2.39996323f;
        const float Radius = 14500.0f + (Index % 13) * 1650.0f;
        const float X = 19000.0f + FMath::Cos(Angle) * Radius;
        const float Y = -9000.0f + FMath::Sin(Angle) * Radius;

        if (FMath::Abs(X + 11500.0f) < 14500.0f && FMath::Abs(Y + 13500.0f) < 14500.0f)
        {
            continue;
        }

        const float Ground = SampleHeight(X, Y);
        const float TreeHeight = 520.0f + (Index % 9) * 78.0f;
        const float TreeRadius = TreeHeight * 0.24f;

        TArray<FVector> Vertices;
        TArray<int32> Triangles;
        TArray<FVector> Normals;
        TArray<FVector2D> UVs;
        TArray<FLinearColor> Colors;

        AddCylinder(FVector::ZeroVector, TreeRadius * 0.18f, TreeHeight * 0.34f, Sides,
            FLinearColor(0.20f, 0.17f, 0.13f, 1.0f), Vertices, Triangles, Normals, UVs, Colors);
        AddCone(FVector(0.0f, 0.0f, TreeHeight * 0.18f), TreeRadius, TreeHeight * 0.62f, Sides,
            FLinearColor(0.16f, 0.25f, 0.23f, 1.0f), Vertices, Triangles, Normals, UVs, Colors);
        AddCone(FVector(0.0f, 0.0f, TreeHeight * 0.42f), TreeRadius * 0.78f, TreeHeight * 0.48f, Sides,
            FLinearColor(0.22f, 0.32f, 0.29f, 1.0f), Vertices, Triangles, Normals, UVs, Colors);

        // Thin pale caps suggest settled snow on the upper surfaces of the boughs.
        AddCone(FVector(0.0f, 0.0f, TreeHeight * 0.25f), TreeRadius * 0.48f, TreeHeight * 0.13f, Sides,
            FLinearColor(0.78f, 0.86f, 0.90f, 1.0f), Vertices, Triangles, Normals, UVs, Colors);
        AddCone(FVector(0.0f, 0.0f, TreeHeight * 0.53f), TreeRadius * 0.34f, TreeHeight * 0.12f, Sides,
            FLinearColor(0.88f, 0.93f, 0.96f, 1.0f), Vertices, Triangles, Normals, UVs, Colors);

        UProceduralMeshComponent* TreeMesh = NewObject<UProceduralMeshComponent>(this);
        if (!TreeMesh)
        {
            continue;
        }

        TreeMesh->SetupAttachment(TerrainMesh);
        TreeMesh->SetRelativeLocation(FVector(X, Y, Ground));
        TreeMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        TreeMesh->SetCastShadow(true);
        TreeMesh->bUseAsyncCooking = false;
        AddInstanceComponent(TreeMesh);
        TreeMesh->RegisterComponent();
        TreeMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, false);

        WindTrees.Add(TreeMesh);
        TreeSwayPhases.Add(FMath::FRandRange(0.0f, 2.0f * PI));
        // Taller trees have a slower, more restrained response to gusts.
        TreeSwayResponses.Add(FMath::Sqrt(620.0f / TreeHeight));
        TreeHeights.Add(TreeHeight);
    }
}

void AArcticTestValley::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    const APawn* PlayerPawn = World->GetFirstPlayerController()
        ? World->GetFirstPlayerController()->GetPawn()
        : nullptr;
    UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>();
    if (Weather)
    {
        Weather->AdvanceWeather(DeltaSeconds);
    }

    const FArcticWeatherSample PlayerWeather = Weather
        ? Weather->GetWeatherAtLocation(PlayerPawn ? PlayerPawn->GetActorLocation() : GetActorLocation())
        : FArcticWeatherSample();
    UpdateIceCracks(DeltaSeconds, PlayerPawn, PlayerWeather.AirTemperatureC);

    FVector WindDirection(1.0f, 0.22f, 0.0f);
    float WindSpeed = 480.0f;
    float GustIntensity = 0.32f;

    if (Weather)
    {
        WindDirection = Weather->GetWindDirection().GetSafeNormal2D();
        WindSpeed = Weather->GetBaseWindSpeed();
        GustIntensity = Weather->GetBaseGustIntensity();

        // Estimate shelter from nearby trees, favouring trees on the upwind side.
        float ShelterDensity = 0.0f;
        if (PlayerPawn)
        {
            const FVector PlayerLocation = PlayerPawn->GetActorLocation();
            for (const UProceduralMeshComponent* Tree : WindTrees)
            {
                if (!IsValid(Tree))
                {
                    continue;
                }

                const FVector ToTree = Tree->GetComponentLocation() - PlayerLocation;
                const float Distance = ToTree.Size2D();
                if (Distance > 3600.0f || Distance < 1.0f)
                {
                    continue;
                }

                const float DistanceWeight = 1.0f - FMath::Clamp(Distance / 3600.0f, 0.0f, 1.0f);
                const float UpwindAlignment = FVector::DotProduct(ToTree.GetSafeNormal2D(), WindDirection);
                const float DirectionWeight = 0.30f + 0.70f * FMath::Max(0.0f, UpwindAlignment);
                ShelterDensity += FMath::Square(DistanceWeight) * DirectionWeight;
            }
        }

        const float TargetShelter = FMath::Clamp(ShelterDensity / 4.5f, 0.0f, 1.0f);
        Weather->SetForestShelter(TargetShelter, DeltaSeconds);

        // Keep the forest canopy exposed to ambient weather. Only player-local
        // effects (snowfall, wind response, and visibility) consume the sheltered values.
        const float Shelter = Weather->GetForestShelter();
        const float Visibility = PlayerWeather.Visibility;
        const float StormFog = FMath::Lerp(0.0028f, 0.018f, 1.0f - Visibility);
        HeightFog->FogDensity = StormFog * (1.0f - Shelter * 0.24f);
        HeightFog->FogInscatteringColor = FLinearColor::LerpUsingHSV(
            FLinearColor(0.62f, 0.73f, 0.82f),
            FLinearColor(0.43f, 0.54f, 0.64f),
            1.0f - Visibility);
    }

    if (WindDirection.IsNearlyZero())
    {
        WindDirection = FVector(1.0f, 0.0f, 0.0f);
    }

    const float Time = World->GetTimeSeconds();
    const float WindStrength = FMath::Clamp(WindSpeed / 900.0f, 0.0f, 1.6f);
    const float Gust = FMath::Clamp(GustIntensity, 0.0f, 1.0f);
    UpdateFallingTreeSnow(DeltaSeconds, WindDirection, WindSpeed, Gust);
    UpdateSnowAccumulation(DeltaSeconds);

    for (int32 Index = 0; Index < WindTrees.Num(); ++Index)
    {
        UProceduralMeshComponent* Tree = WindTrees[Index];
        if (!IsValid(Tree))
        {
            continue;
        }

        const float Response = TreeSwayResponses.IsValidIndex(Index) ? TreeSwayResponses[Index] : 1.0f;
        const float Phase = TreeSwayPhases.IsValidIndex(Index) ? TreeSwayPhases[Index] : 0.0f;
        const float Frequency = 1.15f + Response * 1.35f;
        const float Wave = FMath::Sin(Time * Frequency + Phase);
        const float SecondaryWave = FMath::Sin(Time * (Frequency * 0.47f) + Phase * 1.7f);
        const float GustPulse = 0.72f + Gust * (0.28f + 0.22f * FMath::Sin(Time * 0.63f + Phase));
        const float Angle = (1.0f + WindStrength * 5.5f) * Response
            * GustPulse * (Wave * 0.72f + SecondaryWave * 0.28f);

        // Wind direction determines the lean axis; each tree keeps its own phase.
        const float Pitch = WindDirection.X * Angle;
        const float Roll = -WindDirection.Y * Angle;
        Tree->SetRelativeRotation(FRotator(Pitch, 0.0f, Roll));
    }
}

void AArcticTestValley::UpdateFallingTreeSnow(
    const float DeltaSeconds,
    const FVector& WindDirection,
    const float WindSpeed,
    const float GustIntensity)
{
    SnowSheddingCooldown = FMath::Max(0.0f, SnowSheddingCooldown - DeltaSeconds);

    // Only shed snow during sustained wind and meaningful gusts; emission is deliberately sparse.
    if (SnowSheddingCooldown <= 0.0f && WindSpeed > 380.0f && GustIntensity > 0.24f && !WindTrees.IsEmpty())
    {
        const float GustPulse = FMath::Abs(FMath::Sin(GetWorld()->GetTimeSeconds() * 1.7f));
        if (GustPulse > 0.62f)
        {
            const int32 EmitCount = FMath::Clamp(FMath::RoundToInt(1.0f + GustIntensity * 3.0f), 1, 4);
            for (int32 EmitIndex = 0; EmitIndex < EmitCount; ++EmitIndex)
            {
                const int32 TreeIndex = FMath::RandRange(0, WindTrees.Num() - 1);
                UProceduralMeshComponent* Tree = WindTrees[TreeIndex];
                if (!IsValid(Tree) || !TreeHeights.IsValidIndex(TreeIndex))
                {
                    continue;
                }

                const float Height = TreeHeights[TreeIndex];
                const FVector TreeLocation = Tree->GetRelativeLocation();
                const float BranchHeight = Height * FMath::FRandRange(0.30f, 0.82f);
                const float Spread = Height * 0.12f;
                const FVector LocalOffset(FMath::FRandRange(-Spread, Spread),
                    FMath::FRandRange(-Spread, Spread), BranchHeight);

                FallingSnowPositions.Add(TreeLocation + LocalOffset);
                if (EmitIndex == 0 && AudioEnvironment.IsValid())
                {
                    AudioEnvironment->PlayTreeSnowShedding(
                        GetActorTransform().TransformPosition(TreeLocation + LocalOffset), GustIntensity);
                }
                FallingSnowVelocities.Add(WindDirection * (WindSpeed * 0.10f)
                    + FVector(FMath::FRandRange(-35.0f, 35.0f),
                        FMath::FRandRange(-35.0f, 35.0f),
                        FMath::FRandRange(35.0f, 95.0f)));
                FallingSnowLifetimes.Add(FMath::FRandRange(1.1f, 2.2f));
            }
            SnowSheddingCooldown = FMath::Lerp(1.35f, 0.55f, GustIntensity);
        }
    }

    for (int32 Index = FallingSnowPositions.Num() - 1; Index >= 0; --Index)
    {
        FallingSnowLifetimes[Index] -= DeltaSeconds;
        if (FallingSnowLifetimes[Index] <= 0.0f)
        {
            FallingSnowPositions.RemoveAtSwap(Index, 1, EAllowShrinking::No);
            FallingSnowVelocities.RemoveAtSwap(Index, 1, EAllowShrinking::No);
            FallingSnowLifetimes.RemoveAtSwap(Index, 1, EAllowShrinking::No);
            continue;
        }

        FallingSnowVelocities[Index].Z -= 185.0f * DeltaSeconds;
        FallingSnowPositions[Index] += FallingSnowVelocities[Index] * DeltaSeconds;
        FallingSnowVelocities[Index] *= FMath::Max(0.0f, 1.0f - DeltaSeconds * 0.22f);
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    constexpr float HalfSize = 9.0f;
    Vertices.Reserve(FallingSnowPositions.Num() * 4);
    Triangles.Reserve(FallingSnowPositions.Num() * 6);

    for (int32 Index = 0; Index < FallingSnowPositions.Num(); ++Index)
    {
        const FVector P = FallingSnowPositions[Index];
        const int32 Base = Vertices.Num();
        Vertices.Add(P + FVector(-HalfSize, -HalfSize, 0.0f));
        Vertices.Add(P + FVector(HalfSize, -HalfSize, 0.0f));
        Vertices.Add(P + FVector(-HalfSize, HalfSize, 0.0f));
        Vertices.Add(P + FVector(HalfSize, HalfSize, 0.0f));
        Triangles.Append({Base, Base + 1, Base + 2, Base + 1, Base + 3, Base + 2});
        Normals.Append({FVector::UpVector, FVector::UpVector, FVector::UpVector, FVector::UpVector});
        UVs.Append({FVector2D(0.0f, 0.0f), FVector2D(1.0f, 0.0f),
            FVector2D(0.0f, 1.0f), FVector2D(1.0f, 1.0f)});
        const float Alpha = FMath::Clamp(FallingSnowLifetimes[Index] / 2.2f, 0.15f, 1.0f);
        Colors.Append({FLinearColor(0.92f, 0.97f, 1.0f, Alpha),
            FLinearColor(0.92f, 0.97f, 1.0f, Alpha),
            FLinearColor(0.92f, 0.97f, 1.0f, Alpha),
            FLinearColor(0.92f, 0.97f, 1.0f, Alpha)});
    }

    FallingTreeSnowMesh->ClearMeshSection(0);
    if (!Vertices.IsEmpty())
    {
        FallingTreeSnowMesh->CreateMeshSection_LinearColor(
            0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
    }
}

void AArcticTestValley::BuildSnowDrifts()
{
    using namespace ArcticValley;

    SnowDeposits.Reset();
    SnowDriftVertices.Reset();
    SnowDriftTriangles.Reset();
    SnowDriftNormals.Reset();
    SnowDriftUVs.Reset();
    SnowDriftColors.Reset();

    FVector WindDirection(1.0f, 0.22f, 0.0f);
    float WindSpeed = 480.0f;
    if (const UWorld* World = GetWorld())
    {
        if (const UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>())
        {
            WindDirection = Weather->GetWindDirection().GetSafeNormal2D();
            WindSpeed = Weather->GetBaseWindSpeed();
        }
    }
    if (WindDirection.IsNearlyZero()) WindDirection = FVector(1.0f, 0.0f, 0.0f);

    constexpr int32 Grid = 8;
    constexpr int32 Drifts = 34;
    for (int32 DriftIndex = 0; DriftIndex < Drifts; ++DriftIndex)
    {
        const float Angle = DriftIndex * 2.39996323f + 0.35f;
        const float Radius = 9000.0f + (DriftIndex % 7) * 5100.0f;
        const float CenterX = -9000.0f + FMath::Cos(Angle) * Radius;
        const float CenterY = 6500.0f + FMath::Sin(Angle) * Radius;
        if (FMath::Abs(CenterX + 11500.0f) < 13500.0f && FMath::Abs(CenterY + 13500.0f) < 13500.0f)
        {
            continue;
        }

        FArcticSnowDeposit Deposit;
        Deposit.Center = FVector(CenterX, CenterY, 0.0f);
        Deposit.WindDirection = WindDirection;
        Deposit.CrossWind = FVector(-WindDirection.Y, WindDirection.X, 0.0f);
        Deposit.Length = 420.0f + (DriftIndex % 5) * 115.0f;
        Deposit.Width = Deposit.Length * 0.58f;
        Deposit.DepthCm = 18.0f + FMath::Clamp(WindSpeed / 30.0f, 0.0f, 18.0f);

        // Nearby trees shelter deposits from scouring gusts and encourage deeper settling.
        float NearbyCover = 0.0f;
        for (const UProceduralMeshComponent* Tree : WindTrees)
        {
            if (!IsValid(Tree)) continue;
            const float Distance = FVector::Dist2D(Tree->GetRelativeLocation(), Deposit.Center);
            if (Distance < 2200.0f)
            {
                NearbyCover += 1.0f - Distance / 2200.0f;
            }
        }
        Deposit.Shelter = FMath::Clamp(NearbyCover / 3.0f, 0.0f, 1.0f);
        SnowDeposits.Add(Deposit);
    }

    const int32 VerticesPerPatch = (Grid + 1) * (Grid + 1);
    const int32 IndicesPerPatch = Grid * Grid * 6;
    SnowDriftVertices.Reserve(SnowDeposits.Num() * VerticesPerPatch);
    SnowDriftNormals.Reserve(SnowDeposits.Num() * VerticesPerPatch);
    SnowDriftUVs.Reserve(SnowDeposits.Num() * VerticesPerPatch);
    SnowDriftColors.Reserve(SnowDeposits.Num() * VerticesPerPatch);
    SnowDriftTriangles.Reserve(SnowDeposits.Num() * IndicesPerPatch);

    for (int32 DriftIndex = 0; DriftIndex < SnowDeposits.Num(); ++DriftIndex)
    {
        const FArcticSnowDeposit& Deposit = SnowDeposits[DriftIndex];
        const int32 BaseIndex = SnowDriftVertices.Num();
        for (int32 Y = 0; Y <= Grid; ++Y)
        {
            for (int32 X = 0; X <= Grid; ++X)
            {
                const float U = static_cast<float>(X) / Grid * 2.0f - 1.0f;
                const float V = static_cast<float>(Y) / Grid * 2.0f - 1.0f;
                const FVector Offset = Deposit.WindDirection * (U * Deposit.Length)
                    + Deposit.CrossWind * (V * Deposit.Width);
                const float Ellipse = U * U + V * V;
                const float Mound = Deposit.DepthCm * FMath::Exp(-Ellipse * 2.35f);
                const float Tail = FMath::Max(0.0f, U) * Deposit.DepthCm * 0.10f;
                const float LocalX = Deposit.Center.X + Offset.X;
                const float LocalY = Deposit.Center.Y + Offset.Y;
                SnowDriftVertices.Add(FVector(LocalX, LocalY, SampleHeight(LocalX, LocalY) + Mound + Tail + 2.0f));
                SnowDriftNormals.Add(FVector::UpVector);
                SnowDriftUVs.Add(FVector2D(static_cast<float>(X) / Grid, static_cast<float>(Y) / Grid));
                const float Blend = FMath::Clamp(1.0f - Ellipse * 0.22f, 0.0f, 1.0f);
                SnowDriftColors.Add(FLinearColor::LerpUsingHSV(
                    FLinearColor(0.66f, 0.76f, 0.81f, 1.0f),
                    FLinearColor(0.91f, 0.95f, 0.98f, 1.0f), Blend));
            }
        }

        for (int32 Y = 0; Y < Grid; ++Y)
        {
            for (int32 X = 0; X < Grid; ++X)
            {
                const int32 A = BaseIndex + Y * (Grid + 1) + X;
                const int32 B = A + 1;
                const int32 C = A + Grid + 1;
                const int32 D = C + 1;
                SnowDriftTriangles.Append({A, B, C, B, D, C});
            }
        }
    }

    RebuildSnowDriftMesh();
}

void AArcticTestValley::UpdateSnowAccumulation(const float DeltaSeconds)
{
    SnowAccumulationTimer += DeltaSeconds;
    if (SnowAccumulationTimer < 1.25f || SnowDeposits.IsEmpty())
    {
        return;
    }

    const float StepSeconds = FMath::Min(SnowAccumulationTimer, 3.0f);
    SnowAccumulationTimer = 0.0f;
    const UArcticWeatherSubsystem* WeatherSubsystem = GetWorld()
        ? GetWorld()->GetSubsystem<UArcticWeatherSubsystem>()
        : nullptr;

    bool bChanged = false;
    for (FArcticSnowDeposit& Deposit : SnowDeposits)
    {
        const FArcticWeatherSample LocalWeather = WeatherSubsystem
            ? WeatherSubsystem->GetWeatherAtLocation(Deposit.Center)
            : FArcticWeatherSample();
        const FVector LocalWind = LocalWeather.WindDirection.IsNearlyZero()
            ? FVector(1.0f, 0.0f, 0.0f)
            : LocalWeather.WindDirection.GetSafeNormal2D();
        const float LocalColdFactor = FMath::Clamp((-LocalWeather.AirTemperatureC + 1.0f) / 24.0f, 0.0f, 1.0f);
        const float LocalWindFactor = FMath::Clamp(LocalWeather.WindSpeed / 900.0f, 0.0f, 1.5f);
        const float LocalGust = FMath::Clamp(LocalWeather.GustIntensity, 0.0f, 1.0f);
        const float LocalSnowfall = FMath::Clamp(LocalWeather.SnowfallIntensity, 0.0f, 1.0f);
        const float SettlingRate = LocalSnowfall * LocalColdFactor * (0.0015f + Deposit.Shelter * 0.0025f);
        const float WindwardScour = LocalWindFactor * LocalGust * (1.0f - Deposit.Shelter) * 0.00065f;
        const float LeewardDrift = LocalWindFactor * (0.00025f + LocalGust * 0.00055f);
        const float TemperatureMelt = FMath::Max(0.0f, LocalWeather.AirTemperatureC + 1.0f) * 0.00022f;
        const float DeltaDepth = (SettlingRate - WindwardScour + LeewardDrift - TemperatureMelt) * StepSeconds;
        const float NewDepth = FMath::Clamp(Deposit.DepthCm + DeltaDepth, 4.0f, 160.0f);
        if (!FMath::IsNearlyEqual(NewDepth, Deposit.DepthCm, 0.002f))
        {
            Deposit.DepthCm = NewDepth;
            Deposit.WindDirection = LocalWind;
            Deposit.CrossWind = FVector(-LocalWind.Y, LocalWind.X, 0.0f);
            bChanged = true;
        }
    }

    if (bChanged)
    {
        RebuildSnowDriftMesh();
    }
}

void AArcticTestValley::RebuildSnowDriftMesh()
{
    constexpr int32 Grid = 8;
    const int32 VerticesPerPatch = (Grid + 1) * (Grid + 1);
    for (int32 DriftIndex = 0; DriftIndex < SnowDeposits.Num(); ++DriftIndex)
    {
        const FArcticSnowDeposit& Deposit = SnowDeposits[DriftIndex];
        const int32 BaseIndex = DriftIndex * VerticesPerPatch;
        for (int32 Y = 0; Y <= Grid; ++Y)
        {
            for (int32 X = 0; X <= Grid; ++X)
            {
                const int32 VertexIndex = BaseIndex + Y * (Grid + 1) + X;
                const float U = static_cast<float>(X) / Grid * 2.0f - 1.0f;
                const float V = static_cast<float>(Y) / Grid * 2.0f - 1.0f;
                const FVector Offset = Deposit.WindDirection * (U * Deposit.Length)
                    + Deposit.CrossWind * (V * Deposit.Width);
                const float Ellipse = U * U + V * V;
                const float Mound = Deposit.DepthCm * FMath::Exp(-Ellipse * 2.35f);
                const float Tail = FMath::Max(0.0f, U) * Deposit.DepthCm * 0.10f;
                const float LocalX = Deposit.Center.X + Offset.X;
                const float LocalY = Deposit.Center.Y + Offset.Y;
                SnowDriftVertices[VertexIndex] = FVector(
                    LocalX, LocalY, SampleHeight(LocalX, LocalY) + Mound + Tail + 2.0f);
            }
        }
    }

    if (SnowDriftMesh && !SnowDriftVertices.IsEmpty())
    {
        if (SnowDriftMesh->GetNumSections() == 0)
        {
            SnowDriftMesh->CreateMeshSection_LinearColor(
                0, SnowDriftVertices, SnowDriftTriangles, SnowDriftNormals,
                SnowDriftUVs, SnowDriftColors, {}, false);
        }
        else
        {
            SnowDriftMesh->UpdateMeshSection_LinearColor(
                0, SnowDriftVertices, SnowDriftNormals, SnowDriftUVs, SnowDriftColors, {});
        }
    }
}
}
