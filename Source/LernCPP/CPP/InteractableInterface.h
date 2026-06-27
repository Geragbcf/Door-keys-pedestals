#pragma once
#include "CoreMinimal.h"
#include "InteractableInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UInteractableInterface : public UInterface
{
    GENERATED_BODY()
};

class IInteractableInterface
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
    void OnInteract();
    
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
    bool IsDialogueActive() const;
};
