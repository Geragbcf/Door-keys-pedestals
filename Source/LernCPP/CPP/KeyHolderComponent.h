#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KeyHolderComponent.generated.h"

class AKeyItem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LERNCPP_API UKeyHolderComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UKeyHolderComponent();

    UFUNCTION(BlueprintPure, Category = "Key")
    bool HasKey() const { return HeldKey != nullptr; }

    UFUNCTION(BlueprintPure, Category = "Key")
    AKeyItem* GetHeldKey() const { return HeldKey; }

    void SetHeldKey(AKeyItem* Key);
    void ClearHeldKey();

private:
    UPROPERTY()
    AKeyItem* HeldKey = nullptr;
};
