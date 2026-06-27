#include "Pedestal.h"
#include "CPP/KeyItem.h"
#include "CPP/KeyHolderComponent.h"
#include "CPP/CloseDoor.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

APedestal::APedestal()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    PedestalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestalMesh"));
    PedestalMesh->SetupAttachment(Root);
    PedestalMesh->SetCollisionProfileName(TEXT("BlockDynamic"));

    KeyAttachPoint = CreateDefaultSubobject<USceneComponent>(TEXT("KeyAttachPoint"));
    KeyAttachPoint->SetupAttachment(Root);
}

void APedestal::BeginPlay()
{
    Super::BeginPlay();
}

void APedestal::OnInteract_Implementation()
{
    if (bHasKey) return;

    ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!PlayerChar) return;

    UKeyHolderComponent* KeyHolder = PlayerChar->FindComponentByClass<UKeyHolderComponent>();
    if (!KeyHolder || !KeyHolder->HasKey()) return;

    AKeyItem* Key = KeyHolder->GetHeldKey();
    if (!Key || Key->IsPlaced()) return;

    KeyHolder->ClearHeldKey();
    PlaceKeyOnPedestal(Key);
}

void APedestal::PlaceKeyOnPedestal(AKeyItem* Key)
{
    PlacedKey = Key;
    bHasKey = true;

    FVector TargetLoc = KeyAttachPoint->GetComponentLocation();
    FRotator TargetRot = KeyAttachPoint->GetComponentRotation();

    Key->StartPlaceLerp(TargetLoc, TargetRot);

    if (TargetDoor)
    {
        TargetDoor->OnKeyPlaced();
    }
}
