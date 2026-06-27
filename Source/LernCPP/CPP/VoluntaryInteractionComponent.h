#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableInterface.h"
#include "VoluntaryInteractionComponent.generated.h"

class ADialogueTrigger;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LERNCPP_API UVoluntaryInteractionComponent : public UActorComponent, public IInteractableInterface
{
    GENERATED_BODY()

public:    
    UVoluntaryInteractionComponent();
    
    UFUNCTION(BlueprintCallable, Category = "Setup")
    void SetOwnerTrigger(ADialogueTrigger* InTrigger);

    virtual void OnInteract_Implementation() override;
    virtual bool IsDialogueActive_Implementation() const override;

protected:
    virtual void BeginPlay() override;

private:
    TWeakObjectPtr<ADialogueTrigger> OwnerTrigger;
};