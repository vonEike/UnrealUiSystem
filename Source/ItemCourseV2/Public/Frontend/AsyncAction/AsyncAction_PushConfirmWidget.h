// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/FrontendTypes/FrontendEnumTypes.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "AsyncAction_PushConfirmWidget.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnConfirmScreenClickedEvent, EConfirmScreenButtonType, ClickedButtonType);
UCLASS()
class ITEMCOURSEV2_API UAsyncAction_PushConfirmWidget : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable,
		meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", DisplayName = "Show Confirm Screen"
			, BlueprintInternalUseOnly = "true"))
	static UAsyncAction_PushConfirmWidget* PushConfirmScreen(
		const UObject* WorldContextObject,
		EConfirmScreenType ScreenType,
		FText InScreenTitle,
		FText InScreenMessage
		);
	
	virtual void Activate() override;
	
	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenClickedEvent OnButtonClicked;
	
private:
	TWeakObjectPtr<UWorld> CachedOwningWorld;
	EConfirmScreenType CachedScreenType;
	FText CachedScreenTitle;
	FText CachedScreenMessage;
};
