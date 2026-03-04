// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/FrontendFunctionLibrary.h"

#include "Frontend/Settings/FrontendDeveloperSettings.h"

TSoftClassPtr<UWidget_ActivatableBase> UFrontendFunctionLibrary::GetFrontendWidgetClassByTag(FGameplayTag InWidgetTag)
{
	const UFrontendDeveloperSettings* FrontendDeveloperSettings = GetDefault<UFrontendDeveloperSettings>();
	
	checkf(FrontendDeveloperSettings->WidgetContainer.Contains(InWidgetTag), TEXT("WidgetContainer does not exist"));
	
	return FrontendDeveloperSettings->WidgetContainer.FindRef(InWidgetTag);
}
