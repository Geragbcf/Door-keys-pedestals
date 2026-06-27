#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP/InteractableInterface.h"
#include "Door.generated.h"

class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class LERNCPP_API ADoor : public AActor, public IInteractableInterface
{
    GENERATED_BODY()

public:
    ADoor();
    virtual void OnInteract_Implementation() override;
    virtual bool IsDialogueActive_Implementation() const override { return false; }

protected:
    virtual void BeginPlay() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* RootDummy;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* DoorMesh;

private:

    UPROPERTY(EditAnywhere, Category = "Settings")
    float OpenAngle = 90.f;
    
    UPROPERTY(EditAnywhere, Category = "Settings")
    float AnimationDuration = 0.5f;

    bool bIsOpen = false;
    bool bIsAnimating = false;
    FRotator ClosedRotation;
    FRotator TargetRotation;
    FRotator StartRotation;
    float AnimationStartTime = 0.f;

    FTimerHandle AnimationTimerHandle;

    void CalculateTargetRotation();
    void StartDoorAnimation(bool bOpen);
    void UpdateDoorAnimation();
    void FinishDoorAnimation();
    
public:
    UFUNCTION(BlueprintCallable, Category = "Door")
    void OpenDoor();
    UFUNCTION(BlueprintPure, Category = "Door")
    USceneComponent* GetRootDummy() const { return RootDummy; }
};