// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

/**
 * 
 */
namespace FrontendGameplayTags
{
	//Widget Stack Tags
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_Modal);
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_GameMenu);
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_GameHud);
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_Frontend);
	
	//Widget Screen Tags
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_StartGameScreen);
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_MainMenuScreen);
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_ConfirmScreen);
	
	// Options Image Tags
	ITEMCOURSEV2_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Image_TestImage);
}
