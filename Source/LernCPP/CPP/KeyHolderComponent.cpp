#include "KeyHolderComponent.h"
#include "CPP/KeyItem.h"

UKeyHolderComponent::UKeyHolderComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UKeyHolderComponent::SetHeldKey(AKeyItem* Key)
{
    HeldKey = Key;
}

void UKeyHolderComponent::ClearHeldKey()
{
    HeldKey = nullptr;
}
