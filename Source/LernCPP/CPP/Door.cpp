#include "Door.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ADoor::ADoor()
{
    PrimaryActorTick.bCanEverTick = false;
    
    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(RootDummy);
    
    DoorMesh->SetCollisionProfileName(TEXT("BlockDynamic"));
    DoorMesh->SetMobility(EComponentMobility::Movable);
    DoorMesh->bEditableWhenInherited = true;
}

void ADoor::BeginPlay()
{
    Super::BeginPlay();
    ClosedRotation = DoorMesh->GetRelativeRotation();
}

void ADoor::OnInteract_Implementation()
{
    if (bIsAnimating) return;
    StartDoorAnimation(!bIsOpen);
}

void ADoor::CalculateTargetRotation()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    APawn* Player = PC ? PC->GetPawn() : nullptr;
    
    float Direction = 1.f;
    if (Player)
    {
        FVector DoorForward = DoorMesh->GetForwardVector();
        FVector ToPlayer = (Player->GetActorLocation() - DoorMesh->GetComponentLocation()).GetSafeNormal2D();
        
        float Side = FVector::CrossProduct(DoorForward, ToPlayer).Z;
        Direction = (Side > 0.f) ? 1.f : -1.f;
    }

    TargetRotation = ClosedRotation;
    TargetRotation.Yaw += OpenAngle * Direction;
}

void ADoor::StartDoorAnimation(bool bOpen)
{
    bIsAnimating = true;
    bIsOpen = bOpen;
    StartRotation = DoorMesh->GetRelativeRotation();

    if (bOpen)
    {
        CalculateTargetRotation();
    }
    else
    {
        TargetRotation = ClosedRotation;
    }

    AnimationStartTime = GetWorld()->GetTimeSeconds();
    
    GetWorld()->GetTimerManager().SetTimer(
        AnimationTimerHandle,
        this,
        &ADoor::UpdateDoorAnimation,0.016f,true);
}

void ADoor::UpdateDoorAnimation()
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

void ADoor::FinishDoorAnimation()
{
    bIsAnimating = false;
    DoorMesh->SetRelativeRotation(bIsOpen ? TargetRotation : ClosedRotation);
    UE_LOG(LogTemp, Warning, TEXT("🏁 Animation FINISHED! Door is now %s"), bIsOpen ? TEXT("OPEN") : TEXT("CLOSED"));
}