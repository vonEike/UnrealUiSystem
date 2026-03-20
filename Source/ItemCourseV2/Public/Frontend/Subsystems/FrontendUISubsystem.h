// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/FrontendTypes/FrontendEnumTypes.h"
#include "Frontend/Widgets/Widget_ActivatableBase.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FrontendUISubsystem.generated.h"

struct FGameplayTag;
class UWidget_ActivatableBase;
class UWidget_PrimaryLayout;
class UFrontendCommonButtonBase;

enum class EAsyncPushWidgetState : uint8
{
	OnCreatedBeforePush,
	AfterPush
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnButtonDescriptionTextUpdatedDelegate, UFrontendCommonButtonBase*,
                                             BroadcastingButton, FText, ButtonDescription);

UCLASS()
class ITEMCOURSEV2_API UFrontendUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UFrontendUISubsystem* Get(const UObject* WorldContextObject);


	//~Begin USubsystem Interface
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	//~End USubsystem Interface

	UFUNCTION(BlueprintCallable)
	void RegisterPrimaryLayoutWidget(UWidget_PrimaryLayout* InCreatedWidget);

	void PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag,
	                                TSoftClassPtr<UWidget_ActivatableBase> InSoftWidgetClass,
	                                TFunction<void(EAsyncPushWidgetState, UWidget_ActivatableBase*)>
	                                AsyncWidgetPushCallback);

	void PushConfirmScreenToModalStackAsync(const EConfirmScreenType& InScreenType, const FText& InScreenTitle,
	                                        const FText& InScreenMsg, TFunction<void(EConfirmScreenButtonType)> ButtonClickedCallback );

	UPROPERTY(BlueprintAssignable)
	FOnButtonDescriptionTextUpdatedDelegate OnButtonDescriptionTextUpdated;

private:
	UPROPERTY(Transient)
	UWidget_PrimaryLayout* PrimaryLayoutWidget;
};
