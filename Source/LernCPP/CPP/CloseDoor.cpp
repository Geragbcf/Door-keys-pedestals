#include "CloseDoor.h"
#include "Components/StaticMeshComponent.h"

ACloseDoor::ACloseDoor()
{
    PrimaryActorTick.bCanEverTick = false;

    RootDummy = CreateDefaultSubobject<USceneComponent>(TEXT("RootDummy"));
    SetRootComponent(RootDummy);
    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(RootDummy);
    DoorMesh->SetCollisionProfileName(TEXT("BlockDynamic"));
    DoorMesh->SetMobility(EComponentMobility::Movable);
    DoorMesh->bEditableWhenInherited = true;
}

void ACloseDoor::BeginPlay()
{
    Super::BeginPlay();
    ClosedRotation = DoorMesh->GetRelativeRotation();
    RemainingPedestals = Pedestals.Num();
    for (APedestal* Ped : Pedestals)
    {
        if (Ped)
        {
            Ped->SetTargetDoor(this);
        }
    }
}

void ACloseDoor::OnKeyPlaced()
{
    if (bIsOpen) return;
    RemainingPedestals--;
    if (RemainingPedestals <= 0)
    {
        OpenDoor();
    }
}

void ACloseDoor::OpenDoor()
{
    if (bIsAnimating || bIsOpen) return;
    StartDoorAnimation();
}

void ACloseDoor::StartDoorAnimation()
{
    bIsAnimating = true;
    bIsOpen = true;
    StartRotation = DoorMesh->GetRelativeRotation();
    CalculateTargetRotation();
    AnimationStartTime = GetWorld()->GetTimeSeconds();
    GetWorld()->GetTimerManager().SetTimer(
        AnimationTimerHandle,
        this,
        &ACloseDoor::UpdateDoorAnimation, 0.016f, true);
}

void ACloseDoor::CalculateTargetRotation()
{
    TargetRotation = ClosedRotation;
    TargetRotation.Yaw += OpenAngle;
}

void ACloseDoor::UpdateDoorAnimation()
{
    float Elapsed = GetWorld()->GetTimeSeconds() - AnimationStartTime;
    float Progress = FMath::Clamp(Elapsed / AnimationDuration, 0.f, 1.f);
    FRotator CurrentRot = FMath::Lerp(StartRotation, TargetRotation, Progress);
    DoorMesh->SetRelativeRotation(CurrentRot);
    if (Progress >= 1.f)
    {
        GetWorld()->GetTimerManager().ClearTimer(AnimationTimerHandle);
        FinishDoorAnimation();
    }
}

void ACloseDoor::FinishDoorAnimation()
{
    bIsAnimating = false;
    DoorMesh->SetRelativeRotation(TargetRotation);
}
