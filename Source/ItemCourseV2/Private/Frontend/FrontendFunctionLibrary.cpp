// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/FrontendFunctionLibrary.h"

#include "Frontend/Settings/FrontendDeveloperSettings.h"

TSoftClassPtr<UWidget_ActivatableBase> UFrontendFunctionLibrary::GetFrontendWidgetClassByTag(FGameplayTag InWidgetTag)
{
	const UFrontendDeveloperSettings* FrontendDeveloperSettings = GetDefault<UFrontendDeveloperSettings>();
	
	checkf(FrontendDeveloperSettings->WidgetContainer.Contains(InWidgetTag), TEXT("WidgetContainer does not exist"));
	
	return FrontendDeveloperSettings->WidgetContainer.FindRef(InWidgetTag);
}

TSoftObjectPtr<UTexture2D> UFrontendFunctionLibrary::GetFrontendSoftImageByTag(FGameplayTag InImageTag)
{
	const UFrontendDeveloperSettings* FrontendDeveloperSettings = GetDefault<UFrontendDeveloperSettings>();
	
	checkf(FrontendDeveloperSettings->OptionsImageContainer.Contains(InImageTag), TEXT("Image does not exist under this tag %s"), *InImageTag.ToString());
	
	return FrontendDeveloperSettings->OptionsImageContainer.FindRef(InImageTag);
	
}
