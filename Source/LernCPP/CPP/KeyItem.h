#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP/InteractableInterface.h"
#include "KeyItem.generated.h"

class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class LERNCPP_API AKeyItem : public AActor, public IInteractableInterface
{
    GENERATED_BODY()

public:
    AKeyItem();
    virtual void OnInteract_Implementation() override;
    virtual bool IsDialogueActive_Implementation() const override { return false; }

    void StartPickupLerp(USceneComponent* TargetSocket);
    void StartPlaceLerp(const FVector& TargetLocation, const FRotator& TargetRotation);

    bool IsHeld() const { return bIsHeld; }
    bool IsPlaced() const { return bIsPlaced; }
    void SetPlaced(bool bPlaced) { bIsPlaced = bPlaced; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* KeyMesh;

private:
    UPROPERTY(EditAnywhere, Category = "Settings")
    float LerpDuration = 0.5f;

    bool bIsHeld = false;
    bool bIsPlaced = false;

    FVector LerpStartLocation;
    FRotator LerpStartRotation;
    FVector LerpTargetLocation;
    FRotator LerpTargetRotation;
    float LerpStartTime = 0.f;
    bool bIsLerping = false;
    bool bLerpToHand = false;

    USceneComponent* HandSocket = nullptr;

    FTimerHandle LerpTimerHandle;

    void UpdateLerp();
    void FinishPickupLerp();
    void FinishPlaceLerp();

public:
    UFUNCTION(BlueprintPure, Category = "Key")
    UStaticMeshComponent* GetKeyMesh() const { return KeyMesh; }
};
