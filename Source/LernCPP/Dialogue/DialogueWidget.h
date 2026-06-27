#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DialogueSlideData.h"
#include "DialogueWidget.generated.h"

class UTextBlock;
class UButton;
class ADialogueTrigger;

UCLASS()
class LERNCPP_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void SetupDialogue(const TArray<FDialogueSlideData>& InSlides, ADialogueTrigger* InTrigger);
	void PlayCurrentSlide();
	int32 GetCurrentIndex() const { return CurrentIndex; }

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget)) UTextBlock* Text_Dialogue;
	UPROPERTY(meta = (BindWidget)) UButton* Button_Next;

private:
	TArray<FDialogueSlideData> Slides;
	int32 CurrentIndex = 0;
	ADialogueTrigger* OwnerTrigger = nullptr;

	UFUNCTION() void OnNextClicked();
	void FinishDialogue();
};