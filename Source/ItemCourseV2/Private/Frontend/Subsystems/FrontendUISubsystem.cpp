// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Subsystems/FrontendUISubsystem.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Engine/AssetManager.h"
#include "Frontend/FrontendFunctionLibrary.h"
#include "Frontend/FrontendGameplayTags.h"
#include "Frontend/FrontendSystemLogging.h"
#include "Frontend/Widgets/Widget_ActivatableBase.h"
#include "Frontend/Widgets/Widget_ConfirmScreen.h"
#include "Frontend/Widgets/Widget_PrimaryLayout.h"

UFrontendUISubsystem* UFrontendUISubsystem::Get(const UObject* WorldContextObject)
{
	if (GEngine)
	{
		UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);

		if (!World)
		{
			UE_LOGFMT(FrontendLogging, Error,
			          "Ptr to UWorld is invalid. Cannot get the reference to world from World Context Object in FrontendUISubsystem.")
			;
			return nullptr;
		}
		return UGameInstance::GetSubsystem<UFrontendUISubsystem>(World->GetGameInstance());
	}
	return nullptr;
}

bool UFrontendUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!CastChecked<UGameInstance>(Outer)->IsDedicatedServerInstance())
	{
		TArray<UClass*> Classes;
		GetDerivedClasses(GetClass(), Classes);
		return Classes.IsEmpty();
	}
	return false;
}

void UFrontendUISubsystem::RegisterPrimaryLayoutWidget(UWidget_PrimaryLayout* InCreatedWidget)
{
	check(InCreatedWidget);

	PrimaryLayoutWidget = InCreatedWidget;

	UE_LOGFMT(FrontendLogging, Log, "Primary layout widget is registered");
}

void UFrontendUISubsystem::PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag,
                                                      TSoftClassPtr<UWidget_ActivatableBase> InSoftWidgetClass,
                                                      TFunction<void(EAsyncPushWidgetState, UWidget_ActivatableBase*)>
                                                      AsyncWidgetPushCallback)
{
	if (InSoftWidgetClass.IsNull())
	{
		UE_LOGFMT(FrontendLogging, Error, "Widget class soft pointer is null in %s", *GetNameSafe(this));
		return;
	}
	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda(
			[InSoftWidgetClass, this, InWidgetStackTag, AsyncWidgetPushCallback]()
			{
				UClass* LoadedWidgetClass = InSoftWidgetClass.Get();

				if (!LoadedWidgetClass)
				{
					UE_LOGFMT(FrontendLogging, Error,
					          "Loaded widget class is invalid. Cannot push widget to the stack async");
					return;
				}
				UCommonActivatableWidgetContainerBase* FoundWidgetStack = PrimaryLayoutWidget->FindWidgetStackByTag(
					InWidgetStackTag);


				UWidget_ActivatableBase* CreatedWidget = FoundWidgetStack->AddWidget<UWidget_ActivatableBase>(
					LoadedWidgetClass,
					[AsyncWidgetPushCallback](UWidget_ActivatableBase& CreatedWidgetInstance)
					{
						AsyncWidgetPushCallback(EAsyncPushWidgetState::OnCreatedBeforePush, &CreatedWidgetInstance);
					});
				AsyncWidgetPushCallback(EAsyncPushWidgetState::AfterPush, CreatedWidget);
			}
		)
	);
}

void UFrontendUISubsystem::PushConfirmScreenToModalStackAsync(const EConfirmScreenType& InScreenType,
                                                              const FText& InScreenTitle, const FText& InScreenMsg,
                                                              TFunction<void(EConfirmScreenButtonType)>
                                                              ButtonClickedCallback)
{
	UConfirmScreenInfoObject* CreatedInfoObject = nullptr;

	switch (InScreenType)
	{
	case EConfirmScreenType::Ok:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateOkScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::YesNo:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateYesNoScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::OkCancel:
		CreatedInfoObject = UConfirmScreenInfoObject::CreateOkCancelScreen(InScreenTitle, InScreenMsg);
		break;
	case EConfirmScreenType::Unknown:
		break;
	default: ;
	}
	check(CreatedInfoObject);

	PushSoftWidgetToStackAsync(
		FrontendGameplayTags::Frontend_WidgetStack_Modal,
		UFrontendFunctionLibrary::GetFrontendWidgetClassByTag(FrontendGameplayTags::Frontend_Widget_ConfirmScreen),
		[CreatedInfoObject, ButtonClickedCallback](EAsyncPushWidgetState InPushState, UWidget_ActivatableBase* InWidget)
		{
			if (InPushState == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				UWidget_ConfirmScreen* ConfirmScreen = CastChecked<UWidget_ConfirmScreen>(InWidget);
				ConfirmScreen->InitConfirmScreen(CreatedInfoObject, ButtonClickedCallback);
			}
		}
	);
}
