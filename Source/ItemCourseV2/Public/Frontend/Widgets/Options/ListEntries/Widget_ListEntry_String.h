// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widget_ListEntry_Base.h"
#include "Widget_ListEntry_String.generated.h"

class UListDataObject_String;
class UFrontendCommonRotator;
class UFrontendCommonButtonBase;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class ITEMCOURSEV2_API UWidget_ListEntry_String : public UWidget_ListEntry_Base
{
	GENERATED_BODY()
	
protected:
	
	//~Begin UUserWidget Interface
	virtual void NativeOnInitialized() override;
	//~End UUserWidget Interface
	
	//~Begin UWidget_ListEntry_Base Interface
	virtual void OnOwningListDataObjectSet(UListDataObject_Base* InOwningListDataObject) override;
	virtual void OnOwningListDataObjectModified(UListDataObject_Base* OwningModifiedData, EOptionListDataModifyReason ModifyReason) override;
	virtual void OnToggleEditableState(bool bIsEditable) override;
	
	//~End UWidget_ListEntry_Base Interface
	
private:
	
	void OnNextSettingButtonPressed();
	
	void OnPreviousSettingButtonPressed();
	
	void OnRotatorValueChanged(int32 Value, bool bUserInitiated);
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess = "true", BindWidget))
	UFrontendCommonButtonBase* CommonButton_NextSetting;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess = "true", BindWidget))
	UFrontendCommonButtonBase* CommonButton_PreviousSetting;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess = "true", BindWidget))
	UFrontendCommonRotator* CommonRotator_AvailableSettings;
	
	UPROPERTY(Transient)
	UListDataObject_String* CachedOwningStringDataObject;
	
};
