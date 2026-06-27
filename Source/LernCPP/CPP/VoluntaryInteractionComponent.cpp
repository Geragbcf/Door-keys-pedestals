#include "VoluntaryInteractionComponent.h"
#include "LernCPP/Dialogue/DialogueTrigger.h"

UVoluntaryInteractionComponent::UVoluntaryInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UVoluntaryInteractionComponent::SetOwnerTrigger(ADialogueTrigger* InTrigger)
{
    OwnerTrigger = InTrigger;
}

void UVoluntaryInteractionComponent::BeginPlay()
{
    Super::BeginPlay();
    if (!OwnerTrigger.IsValid())
    {
        OwnerTrigger = Cast<ADialogueTrigger>(GetOwner());
    }
}

void UVoluntaryInteractionComponent::OnInteract_Implementation()
{
    if (OwnerTrigger.IsValid())
    {
        OwnerTrigger->TryStartDialogue();
    }
}

bool UVoluntaryInteractionComponent::IsDialogueActive_Implementation() const
{
    return OwnerTrigger.IsValid() && OwnerTrigger->IsDialogueActive();
}