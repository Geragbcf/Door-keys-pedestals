#include "KeyItem.h"
#include "KeyHolderComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "LernCPPCharacter.h"

AKeyItem::AKeyItem()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    KeyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KeyMesh"));
    KeyMesh->SetupAttachment(Root);
    KeyMesh->SetCollisionProfileName(TEXT("BlockDynamic"));
    KeyMesh->SetMobility(EComponentMobility::Movable);
    KeyMesh->bEditableWhenInherited = true;
}

void AKeyItem::BeginPlay()
{
    Super::BeginPlay();
}

void AKeyItem::OnInteract_Implementation()
{
    if (bIsHeld || bIsPlaced || bIsLerping) return;

    ALernCPPCharacter* PlayerChar = Cast<ALernCPPCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    if (!PlayerChar) return;

    UKeyHolderComponent* KeyHolder = PlayerChar->FindComponentByClass<UKeyHolderComponent>();
    if (!KeyHolder || KeyHolder->HasKey()) return;

    USceneComponent* Hand = PlayerChar->GetFirstPersonMesh();
    if (!Hand) return;

    KeyHolder->SetHeldKey(this);
    bIsHeld = true;
    StartPickupLerp(Hand);
}

void AKeyItem::StartPickupLerp(USceneComponent* TargetSocket)
{
    bIsLerping = true;
    bLerpToHand = true;
    HandSocket = TargetSocket;

    LerpStartLocation = GetActorLocation();
    LerpStartRotation = GetActorRotation();
    LerpTargetLocation = TargetSocket->GetComponentLocation();
    LerpTargetRotation = TargetSocket->GetComponentRotation();
    LerpStartTime = GetWorld()->GetTimeSeconds();

    SetActorEnableCollision(false);

    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle, this, &AKeyItem::UpdateLerp, 0.016f, true);
}

void AKeyItem::StartPlaceLerp(const FVector& TargetLocation, const FRotator& TargetRotation)
{
    bIsLerping = true;
    bLerpToHand = false;

    LerpStartLocation = GetActorLocation();
    LerpStartRotation = GetActorRotation();
    LerpTargetLocation = TargetLocation;
    LerpTargetRotation = TargetRotation;
    LerpStartTime = GetWorld()->GetTimeSeconds();

    if (HandSocket)
    {
        DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    }

    GetWorld()->GetTimerManager().SetTimer(
        LerpTimerHandle, this, &AKeyItem::UpdateLerp, 0.016f, true);
}

void AKeyItem::UpdateLerp()
{
    float Elapsed = GetWorld()->GetTimeSeconds() - LerpStartTime;
    float Alpha = FMath::Clamp(Elapsed / LerpDuration, 0.f, 1.f);

    FVector NewLocation = FMath::Lerp(LerpStartLocation, LerpTargetLocation, Alpha);
    FRotator NewRotation = FMath::Lerp(LerpStartRotation, LerpTargetRotation, Alpha);

    SetActorLocationAndRotation(NewLocation, NewRotation);

    if (Alpha >= 1.f)
    {
        GetWorld()->GetTimerManager().ClearTimer(LerpTimerHandle);
        if (bLerpToHand)
        {
            FinishPickupLerp();
        }
        else
        {
            FinishPlaceLerp();
        }
    }
}

void AKeyItem::FinishPickupLerp()
{
    bIsLerping = false;
    if (HandSocket)
    {
        AttachToComponent(HandSocket, FAttachmentTransformRules::SnapToTargetIncludingScale);
        SetActorRelativeLocation(FVector::ZeroVector);
        SetActorRelativeRotation(FRotator::ZeroRotator);
    }
}

void AKeyItem::FinishPlaceLerp()
{
    bIsLerping = false;
    bIsHeld = false;
    bIsPlaced = true;
    SetActorEnableCollision(true);
}
