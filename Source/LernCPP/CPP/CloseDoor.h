#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CPP/Pedestal.h"
#include "CloseDoor.generated.h"

class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class LERNCPP_API ACloseDoor : public AActor
{
    GENERATED_BODY()

public:
    ACloseDoor();

    UFUNCTION(BlueprintCallable, Category = "Door")
    void OnKeyPlaced();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* RootDummy;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* DoorMesh;

    UPROPERTY(EditInstanceOnly, Category = "Door Puzzle")
    TArray<APedestal*> Pedestals;

private:
    UPROPERTY(EditAnywhere, Category = "Settings")
    float OpenAngle = 90.f;

    UPROPERTY(EditAnywhere, Category = "Settings")
    float AnimationDuration = 0.5f;

    int32 RemainingPedestals = 0;
    bool bIsOpen = false;
    bool bIsAnimating = false;
    FRotator ClosedRotation;
    FRotator TargetRotation;
    FRotator StartRotation;
    float AnimationStartTime = 0.f;

    FTimerHandle AnimationTimerHandle;

    void OpenDoor();
    void StartDoorAnimation();
    void CalculateTargetRotation();
    void UpdateDoorAnimation();
    void FinishDoorAnimation();
};
