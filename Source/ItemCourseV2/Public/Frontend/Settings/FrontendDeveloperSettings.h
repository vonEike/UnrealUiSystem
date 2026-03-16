// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DeveloperSettings.h"
#include "FrontendDeveloperSettings.generated.h"

class UWidget_ActivatableBase;
/**
 * 
 */
UCLASS(Config= Game, defaultconfig, meta = (DisplayName = "Frontend UI Settings"))
class ITEMCOURSEV2_API UFrontendDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
	public:
	UPROPERTY(Config, EditAnywhere, meta = (DisplayName = "Widget Reference" , Categories = "Frontend.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UWidget_ActivatableBase>> WidgetContainer;
	
	UPROPERTY(Config, EditAnywhere, meta = (DisplayName = "Test Image Reference" , Categories = "Frontend.Image"))
	TMap<FGameplayTag, TSoftObjectPtr<UTexture2D>> OptionsImageContainer;
	
};
