// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/AsyncAction/AsyncAction_PushSoftWidget.h"

#include "Frontend/FrontendSystemLogging.h"
#include "Frontend/Subsystems/FrontendUISubsystem.h"

UAsyncAction_PushSoftWidget* UAsyncAction_PushSoftWidget::PushSoftWidget(const UObject* WorldContextObject,
                                                                         APlayerController* OwningPlayerController,
                                                                         TSoftClassPtr<UWidget_ActivatableBase>
                                                                         InSoftWidgetClass,
                                                                         FGameplayTag InWidgetStackTag,
                                                                         bool bFocusOnNewlyPushedWidget)
{
	checkf(!InSoftWidgetClass.IsNull(), TEXT("PushSoftWidgetToStack was passed a null soft widget class ptr"));

	if (GEngine)
	{
		if (!WorldContextObject)
		{
			UE_LOGFMT(FrontendLogging, Error,
			          "World context object is invalid. Cannot push soft widget to widget stack");
			return nullptr;
		}
		UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);

		UAsyncAction_PushSoftWidget* Node = NewObject<UAsyncAction_PushSoftWidget>();

		Node->CachedOwningWorld = World;
		Node->CachedOwningPC = OwningPlayerController;
		Node->CachedSoftWidgetClass = InSoftWidgetClass;
		Node->CachedWidgetStackTag = InWidgetStackTag;
		Node->bCachedFocusOnNewlyPushedWidget = bFocusOnNewlyPushedWidget;

		Node->RegisterWithGameInstance(World);

		return Node;
	}

	return nullptr;
}

void UAsyncAction_PushSoftWidget::Activate()
{
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CachedOwningWorld.Get());

	if (!FrontendUISubsystem)
	{
		UE_LOGFMT(FrontendLogging, Error,
		          "FrontendUISubsystem is invalid. Cannot activate the node to push soft widget to widget stack");
		return;
	}
	FrontendUISubsystem->
		PushSoftWidgetToStackAsync(
			CachedWidgetStackTag,
			CachedSoftWidgetClass,
			[this](EAsyncPushWidgetState InPushState,
			       UWidget_ActivatableBase* PushedWidget)
			{
				switch (InPushState)
				{
				case EAsyncPushWidgetState::OnCreatedBeforePush:

					PushedWidget->SetOwningPlayer(CachedOwningPC.Get());
					OnWidgetCreatedBeforePush.Broadcast(PushedWidget);

					break;
				case EAsyncPushWidgetState::AfterPush:

					AfterPush.Broadcast(PushedWidget);

					if (bCachedFocusOnNewlyPushedWidget)
					{
						if (UWidget* WidgetToFocus = PushedWidget->
							GetDesiredFocusTarget())
						{
							WidgetToFocus->SetFocus();
						}
					}
					SetReadyToDestroy();
					break;
				default:
					break;
				}
			}
		);
}
