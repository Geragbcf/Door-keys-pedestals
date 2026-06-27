#include "InteractionComponent.h"
#include "VoluntaryInteractionComponent.h"
#include "Camera/CameraComponent.h"
#include "Blueprint/UserWidget.h"
#include "LernCPPCharacter.h"
#include "CPP/InteractableInterface.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; 
}

void UInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (ALernCPPCharacter* Char = Cast<ALernCPPCharacter>(GetOwner()))
	{
		CachedCamera = Char->GetFirstPersonCameraComponent();
	}
	if (HoverWidgetClass)
	{
		ActiveWidget = CreateWidget<UUserWidget>(GetWorld(), HoverWidgetClass);
	}
}

void UInteractionComponent::HideWidget()
{
	if (ActiveWidget && ActiveWidget->IsInViewport())
	{
		ActiveWidget->RemoveFromParent();
	}
}

void UInteractionComponent::OnInteractPressed()
{
	if (TargetVolComp)
	{
		IInteractableInterface::Execute_OnInteract(TargetVolComp);
	}
	else if (TargetActor)
	{
		IInteractableInterface::Execute_OnInteract(TargetActor);
	}

	HideWidget();
	TargetVolComp = nullptr;
	TargetActor = nullptr;
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!CachedCamera) return;

	FVector TraceStart = CachedCamera->GetComponentLocation();
	FVector End = TraceStart + CachedCamera->GetForwardVector() * TraceDistance;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractTrace), true, GetOwner());
	FHitResult Hit;

	if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor)
		{
			UVoluntaryInteractionComponent* VolComp = HitActor->FindComponentByClass<UVoluntaryInteractionComponent>();
			if (VolComp && VolComp->IsActive())
			{
				UE_LOG(LogTemp, Warning, TEXT("🔍 Нашёл VolComp на %s | Active: %d"), *HitActor->GetName(), VolComp->IsActive());
				TargetActor = HitActor;
				TargetVolComp = VolComp;
				ShowWidget(HitActor);
				return;
			}

			if (HitActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
			{
				UE_LOG(LogTemp, Warning, TEXT("🚪 Обычный интерактивный объект: %s"), *HitActor->GetName());
				TargetActor = HitActor;
				TargetVolComp = nullptr;
				ShowWidget(HitActor);
				return;
			}
		}
	}

	if (TargetVolComp || TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("❌ Вышли из зоны взаимодействия"));
		HideWidget();
		TargetVolComp = nullptr;
		TargetActor = nullptr;
	}
}

void UInteractionComponent::ShowWidget(AActor* Actor)
{
	if (!ActiveWidget) 
	{
		UE_LOG(LogTemp, Error, TEXT("⚠️ ActiveWidget = nullptr! Проверь HoverWidgetClass в деталях компонента или BP."));
		return;
	}
	if (!Actor) return;

	bool bDialogueActive = false;
	if (TargetVolComp) bDialogueActive = IInteractableInterface::Execute_IsDialogueActive(TargetVolComp);
	else if (TargetActor) bDialogueActive = IInteractableInterface::Execute_IsDialogueActive(TargetActor);

	if (!bDialogueActive)
	{
		if (!ActiveWidget->IsInViewport())
		{
			UE_LOG(LogTemp, Warning, TEXT("🖼️ Показываю виджет для %s"), *Actor->GetName());
			ActiveWidget->AddToViewport();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("⏸️ Диалог уже активен, виджет скрыт"));
	}
}