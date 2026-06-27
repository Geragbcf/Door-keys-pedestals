#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP/InteractableInterface.h"
#include "Pedestal.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class AKeyItem;
class ACloseDoor;

UCLASS()
class LERNCPP_API APedestal : public AActor, public IInteractableInterface
{
    GENERATED_BODY()

public:
    APedestal();
    virtual void OnInteract_Implementation() override;
    virtual bool IsDialogueActive_Implementation() const override { return false; }

    bool HasKey() const { return bHasKey; }

    UPROPERTY(EditInstanceOnly, Category = "Door Puzzle")
    ACloseDoor* TargetDoor;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* PedestalMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* KeyAttachPoint;

private:
    UPROPERTY(EditAnywhere, Category = "Settings")
    float LerpDuration = 0.5f;

    bool bHasKey = false;
    AKeyItem* PlacedKey = nullptr;

    void PlaceKeyOnPedestal(AKeyItem* Key);

public:
    UFUNCTION(BlueprintCallable, Category = "Pedestal")
    void SetTargetDoor(ACloseDoor* Door) { TargetDoor = Door; }

    UFUNCTION(BlueprintPure, Category = "Pedestal")
    USceneComponent* GetKeyAttachPoint() const { return KeyAttachPoint; }
};
