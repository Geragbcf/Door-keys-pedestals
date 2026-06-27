#include "DialogueWidget.h"
#include "DialogueTrigger.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UDialogueWidget::SetupDialogue(const TArray<FDialogueSlideData>& InSlides, ADialogueTrigger* InTrigger)
{
	Slides = InSlides;
	OwnerTrigger = InTrigger;
	CurrentIndex = 0;
}

void UDialogueWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (Button_Next)
		Button_Next->OnClicked.AddDynamic(this, &UDialogueWidget::OnNextClicked);
}

void UDialogueWidget::PlayCurrentSlide()
{
	if (CurrentIndex >= Slides.Num())
	{
		FinishDialogue();
		return;
	}

	const FDialogueSlideData& Slide = Slides[CurrentIndex];

	if (Slide.Text.IsEmpty())
	{
		FinishDialogue();
		return;
	}
	else
	{
		Text_Dialogue->SetText(Slide.Text);
	}

	if (Slide.VoiceLine)
		UGameplayStatics::PlaySound2D(GetWorld(), Slide.VoiceLine);

}

void UDialogueWidget::OnNextClicked()
{
	CurrentIndex++;
	if (OwnerTrigger)
		OwnerTrigger->AdvanceSlide(CurrentIndex);
	
	PlayCurrentSlide();
}

void UDialogueWidget::FinishDialogue()
{
	if (OwnerTrigger)
		OwnerTrigger->ReturnCameraAndControl();
	
	RemoveFromParent();
}