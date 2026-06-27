#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LernCPP/Dialogue/DialogueTrigger.h"
#include "InteractionComponent.generated.h"

class UUserWidget;
class AActor;
class UCameraComponent;
class UVoluntaryInteractionComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LERNCPP_API UInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:	
    UInteractionComponent();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
    virtual void BeginPlay() override;

public:	
    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UUserWidget> HoverWidgetClass;

    UPROPERTY(EditAnywhere, Category = "Trace")
    float TraceDistance = 300.f;

    UFUNCTION(BlueprintCallable, Category = "Interaction")
    void OnInteractPressed();
	
private:
    UPROPERTY()
    UUserWidget* ActiveWidget = nullptr;

    AActor* TargetActor = nullptr;
    UCameraComponent* CachedCamera = nullptr;

    void ShowWidget(AActor* Actor);
    void HideWidget();
    
    UPROPERTY() UVoluntaryInteractionComponent* TargetVolComp = nullptr;

    FVector Start;
    FVector ForwardDir;
};