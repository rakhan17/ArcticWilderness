#include "ArcticMenuCabin.h"

#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AArcticMenuCabin::AArcticMenuCabin()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    auto AddPart = [this](const TCHAR* Name, UStaticMesh* Mesh, const FVector& Location,
        const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator) -> UStaticMeshComponent*
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(FName(Name));
        Part->SetupAttachment(SceneRoot);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetRelativeRotation(Rotation);
        Part->SetStaticMesh(Mesh);
        Part->SetMobility(EComponentMobility::Movable);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(true);
        return Part;
    };

    // Main timber volume and steep snow-loaded roof.
    AddPart(TEXT("CabinBody"), CubeMesh.Object, FVector(0, 0, 250), FVector(6.0f, 5.0f, 2.5f));
    AddPart(TEXT("RoofLeft"), CubeMesh.Object, FVector(-300, 0, 510), FVector(3.7f, 5.8f, 0.22f), FRotator(-25, 0, 0));
    AddPart(TEXT("RoofRight"), CubeMesh.Object, FVector(300, 0, 510), FVector(3.7f, 5.8f, 0.22f), FRotator(25, 0, 0));
    AddPart(TEXT("SnowRoofCap"), CubeMesh.Object, FVector(0, 0, 570), FVector(0.24f, 5.9f, 0.18f));
    AddPart(TEXT("FrontEaveBeam"), CubeMesh.Object, FVector(610, 0, 420), FVector(0.22f, 5.25f, 0.18f));
    AddPart(TEXT("LeftSideBeam"), CubeMesh.Object, FVector(-5, -505, 115), FVector(5.9f, 0.16f, 0.16f));
    AddPart(TEXT("RightSideBeam"), CubeMesh.Object, FVector(-5, 505, 115), FVector(5.9f, 0.16f, 0.16f));
    AddPart(TEXT("FrontDoorLintel"), CubeMesh.Object, FVector(620, 0, 355), FVector(0.18f, 1.08f, 0.16f));
    AddPart(TEXT("DoorHandle"), SphereMesh.Object, FVector(632, -62, 170), FVector(0.07f, 0.07f, 0.07f));

    // Front facade details face the player spawn.
    AddPart(TEXT("FrontDoor"), CubeMesh.Object, FVector(608, 0, 175), FVector(0.12f, 0.92f, 1.75f));
    AddPart(TEXT("WindowFrameA"), CubeMesh.Object, FVector(610, -245, 320), FVector(0.12f, 0.88f, 0.72f));
    AddPart(TEXT("WindowFrameB"), CubeMesh.Object, FVector(610, 245, 320), FVector(0.12f, 0.88f, 0.72f));
    AddPart(TEXT("WindowMullionA"), CubeMesh.Object, FVector(622, -245, 320), FVector(0.08f, 0.07f, 0.72f));
    AddPart(TEXT("WindowMullionB"), CubeMesh.Object, FVector(622, 245, 320), FVector(0.08f, 0.07f, 0.72f));
    AddPart(TEXT("WindowCrossbarA"), CubeMesh.Object, FVector(624, -245, 320), FVector(0.08f, 0.88f, 0.07f));
    AddPart(TEXT("WindowCrossbarB"), CubeMesh.Object, FVector(624, 245, 320), FVector(0.08f, 0.88f, 0.07f));
    AddPart(TEXT("Chimney"), CylinderMesh.Object, FVector(-260, 310, 650), FVector(0.48f, 0.48f, 1.25f));
    AddPart(TEXT("ChimneyCap"), CylinderMesh.Object, FVector(-260, 310, 777), FVector(0.62f, 0.62f, 0.12f));

    WindowLightA = CreateDefaultSubobject<UPointLightComponent>(TEXT("WarmWindowLightA"));
    WindowLightA->SetupAttachment(SceneRoot);
    WindowLightA->SetMobility(EComponentMobility::Movable);
    WindowLightA->SetRelativeLocation(FVector(720, -245, 330));
    WindowLightA->SetIntensity(1800.0f);
    WindowLightA->SetAttenuationRadius(1800.0f);
    WindowLightA->SetLightColor(FLinearColor(1.0f, 0.55f, 0.22f));

    WindowLightB = CreateDefaultSubobject<UPointLightComponent>(TEXT("WarmWindowLightB"));
    WindowLightB->SetupAttachment(SceneRoot);
    WindowLightB->SetMobility(EComponentMobility::Movable);
    WindowLightB->SetRelativeLocation(FVector(720, 245, 330));
    WindowLightB->SetIntensity(1800.0f);
    WindowLightB->SetAttenuationRadius(1800.0f);
    WindowLightB->SetLightColor(FLinearColor(1.0f, 0.58f, 0.27f));

    // Covered porch, timber supports, short steps and simple snow banks.
    AddPart(TEXT("PorchDeck"), CubeMesh.Object, FVector(735, 0, 55), FVector(2.25f, 3.2f, 0.18f));
    AddPart(TEXT("PorchCanopy"), CubeMesh.Object, FVector(745, 0, 465), FVector(1.8f, 3.25f, 0.16f), FRotator(0, 0, 0));
    AddPart(TEXT("PorchPostLeft"), CubeMesh.Object, FVector(820, -285, 255), FVector(0.13f, 0.13f, 2.1f));
    AddPart(TEXT("PorchPostRight"), CubeMesh.Object, FVector(820, 285, 255), FVector(0.13f, 0.13f, 2.1f));
    AddPart(TEXT("PorchRail"), CubeMesh.Object, FVector(825, 0, 155), FVector(0.12f, 2.85f, 0.12f));
    AddPart(TEXT("PorchStepUpper"), CubeMesh.Object, FVector(875, 0, 18), FVector(0.48f, 1.25f, 0.12f));
    AddPart(TEXT("PorchStepLower"), CubeMesh.Object, FVector(930, 0, -12), FVector(0.48f, 1.45f, 0.10f));
    AddPart(TEXT("SnowBankLeft"), SphereMesh.Object, FVector(520, -590, 5), FVector(2.2f, 1.3f, 0.35f));
    AddPart(TEXT("SnowBankRight"), SphereMesh.Object, FVector(500, 590, 5), FVector(2.0f, 1.5f, 0.32f));
    AddPart(TEXT("SnowBankFront"), SphereMesh.Object, FVector(1010, 330, 2), FVector(1.8f, 1.0f, 0.28f));

    // A small porch chair, grouped around a pivot for a gentle rocking motion.
    RockingChairPivot = CreateDefaultSubobject<USceneComponent>(TEXT("RockingChairPivot"));
    RockingChairPivot->SetupAttachment(SceneRoot);
    RockingChairPivot->SetRelativeLocation(FVector(790, 0, 110));
    auto AddChairPart = [this, &CubeMesh](const TCHAR* Name, const FVector& Location,
        const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(FName(Name));
        Part->SetupAttachment(RockingChairPivot);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetRelativeRotation(Rotation);
        Part->SetStaticMesh(CubeMesh.Object);
        Part->SetMobility(EComponentMobility::Movable);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    };
    AddChairPart(TEXT("ChairSeat"), FVector(0, 0, 0), FVector(1.0f, 1.25f, 0.12f));
    AddChairPart(TEXT("ChairBack"), FVector(-85, 0, 78), FVector(0.12f, 1.25f, 0.9f), FRotator(0, -8, 0));
    AddChairPart(TEXT("ChairArmA"), FVector(0, -105, 42), FVector(1.0f, 0.12f, 0.12f));
    AddChairPart(TEXT("ChairArmB"), FVector(0, 105, 42), FVector(1.0f, 0.12f, 0.12f));
    AddChairPart(TEXT("ChairRunnerA"), FVector(20, -90, -35), FVector(1.6f, 0.10f, 0.08f), FRotator(0, 0, -8));
    AddChairPart(TEXT("ChairRunnerB"), FVector(20, 90, -35), FVector(1.6f, 0.10f, 0.08f), FRotator(0, 0, -8));

    // Distant low-poly fir silhouettes framing the cabin.
    for (int32 Index = 0; Index < 7; ++Index)
    {
        const float Side = (Index % 2 == 0) ? -1.0f : 1.0f;
        const float Depth = 1050.0f + (Index / 2) * 520.0f;
        const float Lateral = Side * (950.0f + (Index % 3) * 360.0f);
        UStaticMeshComponent* Trunk = AddPart(*FString::Printf(TEXT("MenuTreeTrunk_%d"), Index),
            CylinderMesh.Object, FVector(-Depth, Lateral, 120), FVector(0.18f, 0.18f, 1.2f));
        UStaticMeshComponent* Crown = AddPart(*FString::Printf(TEXT("MenuTreeCrown_%d"), Index),
            ConeMesh.Object, FVector(-Depth, Lateral, 390), FVector(1.7f, 1.7f, 4.4f));
        AnimatedTrees.Add(Crown);
        Trunk->SetCastShadow(true);
    }

    // Three simple smoke volumes rise and loop above the chimney.
    for (int32 Index = 0; Index < 3; ++Index)
    {
        UStaticMeshComponent* Puff = AddPart(*FString::Printf(TEXT("ChimneySmoke_%d"), Index),
            SphereMesh.Object, FVector(-260.0f - Index * 28.0f, 310.0f, 790.0f + Index * 90.0f),
            FVector(0.42f + Index * 0.08f, 0.42f + Index * 0.08f, 0.55f));
        Puff->SetCastShadow(false);
        SmokePuffs.Add(Puff);
    }

}

void AArcticMenuCabin::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AnimationTime += DeltaSeconds;

    if (WindowLightA)
    {
        const float FlickerA = 1.0f + 0.035f * FMath::Sin(AnimationTime * 2.7f)
            + 0.018f * FMath::Sin(AnimationTime * 7.1f);
        WindowLightA->SetIntensity(1800.0f * FlickerA);
    }
    if (WindowLightB)
    {
        const float FlickerB = 1.0f + 0.03f * FMath::Sin(AnimationTime * 2.2f + 1.4f)
            + 0.015f * FMath::Sin(AnimationTime * 6.3f);
        WindowLightB->SetIntensity(1800.0f * FlickerB);
    }

    if (RockingChairPivot)
    {
        const float Rock = FMath::Sin(AnimationTime * 1.15f) * 2.8f;
        RockingChairPivot->SetRelativeRotation(FRotator(Rock, 0.0f, 0.0f));
    }

    for (int32 Index = 0; Index < AnimatedTrees.Num(); ++Index)
    {
        if (UStaticMeshComponent* Tree = AnimatedTrees[Index])
        {
            const float Phase = AnimationTime * 0.55f + Index * 1.37f;
            Tree->SetRelativeRotation(FRotator(FMath::Sin(Phase) * 1.8f, 0.0f, 0.0f));
        }
    }

    for (int32 Index = 0; Index < SmokePuffs.Num(); ++Index)
    {
        if (UStaticMeshComponent* Puff = SmokePuffs[Index])
        {
            const float Phase = FMath::Fmod(AnimationTime * 0.22f + Index * 0.31f, 1.0f);
            const float WindDrift = AnimationTime * 9.0f;
            const FVector Base(-260.0f - Index * 28.0f - WindDrift,
                310.0f + Phase * 90.0f + WindDrift * 0.35f, 790.0f + Phase * 420.0f);
            Puff->SetRelativeLocation(Base);
            const float Scale = 0.38f + Phase * 0.45f;
            Puff->SetRelativeScale3D(FVector(Scale, Scale, Scale * 1.25f));
        }
    }
}
