// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/OptionsDataRegistry.h"

#include "Frontend/FrontendFunctionLibrary.h"
#include "Frontend/FrontendGameplayTags.h"
#include "Frontend/Settings/FrontendGameUserSettings.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Collection.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_String.h"
#include "Frontend/Widgets/Options/OptionsDataInteractionHelper.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_StringResolution.h"

#define MAKE_OPTIONS_DATA_CONTROL(GetterOrSetterFuncName) \
	MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UFrontendGameUserSettings, GetterOrSetterFuncName))

void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer)
{
	InitGameplayCollectionTab();
	InitAudioCollectionTab();
	InitVideoCollectionTab();
	InitControlCollectionTab();
}

TArray<UListDataObject_Base*> UOptionsDataRegistry::GetListSourceItemBySelectedId(FName& InTabId)
{
	UListDataObject_Collection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate(
		[InTabId](UListDataObject_Collection* SearchedTab)-> bool
		{
			return SearchedTab->GetDataId() == InTabId;
		}
	);

	checkf(FoundTabCollectionPtr, TEXT("No valid tab found under the ID %s"), *InTabId.ToString());

	UListDataObject_Collection* FoundTabCollection = *FoundTabCollectionPtr;

	TArray<UListDataObject_Base*> AllChildListItems;
	
	for (UListDataObject_Base* ChildListData : FoundTabCollection->GetAllChildListData())
	{
		if (!ChildListData)
		{
			continue;
		}
		AllChildListItems.Add(ChildListData);
		if (ChildListData->HasAnyChildListData())
		{
			FindChildListDataRecursively(ChildListData, AllChildListItems);
		}
	}
	
	return AllChildListItems;
}

void UOptionsDataRegistry::FindChildListDataRecursively(UListDataObject_Base* InParentListData,
	TArray<UListDataObject_Base*>& OutAllChildListData)
{
	if (!InParentListData || !InParentListData->HasAnyChildListData())
	{
		return;
	}
	for (UListDataObject_Base* ChildItem : InParentListData->GetAllChildListData())
	{
		if (!ChildItem)
		{
			continue;
		}
		OutAllChildListData.Add(ChildItem);
		if (ChildItem->HasAnyChildListData())
		{
			FindChildListDataRecursively(ChildItem, OutAllChildListData);
		}
	}
}

void UOptionsDataRegistry::InitGameplayCollectionTab()
{
	UListDataObject_Collection* GameplayTabCollection = NewObject<UListDataObject_Collection>();
	GameplayTabCollection->SetDataId(FName("GameplayTabCollection"));
	GameplayTabCollection->SetDataDisplayName(FText::FromString(TEXT("Gameplay")));
	//Difficulty Tab
	{
		UListDataObject_String* GameDifficulty = NewObject<UListDataObject_String>();
		GameDifficulty->SetDataId(FName("GameDifficulty"));
		GameDifficulty->SetDescriptionRichText(FText::FromString(TEXT(
			"Adjusts the difficulty of the game experience.\n\n<Bold>Easy:</> Focuses on the story experience. Provides the most relaxing combat."
			"\n\n<Bold>Normal:</> Offers slightly harder combat experience\n\n<Bold>Hard:</> Offers a much more challenging combat experience\n\n"
			"<Bold>Vert Hard:</> Provides the most challenging combat experience. Not recommended for first play through.")));
		GameDifficulty->SetDataDisplayName(FText::FromString(TEXT("Game Difficulty")));
		GameDifficulty->AddDynamicOption(TEXT("EASY"), FText::FromString(TEXT("EASY")));
		GameDifficulty->AddDynamicOption(TEXT("MEDIUM"), FText::FromString(TEXT("MEDIUM")));
		GameDifficulty->AddDynamicOption(TEXT("HARD"), FText::FromString(TEXT("HARD")));
		GameDifficulty->SetDefaultValueFromString(TEXT("EASY"));
		GameDifficulty->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentGameDifficulty));
		GameDifficulty->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentGameDifficulty));
		GameDifficulty->SetShouldApplySettingsImmediately(true);
		GameplayTabCollection->AddChildListData(GameDifficulty);
	}

	//Save Options Tab
	{
		UListDataObject_String* SaveOptions = NewObject<UListDataObject_String>();
		SaveOptions->SetDataId(FName("SaveOptions"));
		SaveOptions->SetSoftDescriptionImage(UFrontendFunctionLibrary::GetFrontendSoftImageByTag(FrontendGameplayTags::Frontend_Image_TestImage));
		SaveOptions->SetDataDisplayName(FText::FromString("Save Options"));

		GameplayTabCollection->AddChildListData(SaveOptions);
	}

	RegisteredOptionsTabCollections.Add(GameplayTabCollection);
}

void UOptionsDataRegistry::InitAudioCollectionTab()
{
	UListDataObject_Collection* AudioTabCollection = NewObject<UListDataObject_Collection>();
	AudioTabCollection->SetDataId(FName("AudioTabCollection"));
	AudioTabCollection->SetDataDisplayName(FText::FromString(TEXT("Audio")));
	//Volume Category
	{
		UListDataObject_Collection* VolumeSettingsCollection = NewObject<UListDataObject_Collection>();
		VolumeSettingsCollection->SetDataId(FName("VolumeSettingsCollection"));
		VolumeSettingsCollection->SetDataDisplayName(FText::FromString(TEXT("Volume Settings")));
		
		AudioTabCollection->AddChildListData(VolumeSettingsCollection);
		//Overall Volume
		{
			UListDataObject_Scalar* OverallVolume = NewObject<UListDataObject_Scalar>();
			OverallVolume->SetDataId(FName("OverallVolume"));
			OverallVolume->SetDataDisplayName(FText::FromString(TEXT("Overall Volume")));
			OverallVolume->SetDescriptionRichText(FText::FromString(TEXT("This is description for overall volume")));
			OverallVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			OverallVolume->SetOutputValueRange(TRange<float>(0.f, 2.f));
			OverallVolume->SetSliderStepSize(0.01f);
			OverallVolume->SetDefaultValueFromString(LexToString(1.f));
			OverallVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
			OverallVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			OverallVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetOverallVolume));
			OverallVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetOverallVolume));
			OverallVolume->SetShouldApplySettingsImmediately(true);
			
			VolumeSettingsCollection->AddChildListData(OverallVolume);
		}
		
		//Music Volume
		{
			UListDataObject_Scalar* MusicVolume = NewObject<UListDataObject_Scalar>();
			MusicVolume->SetDataId(FName("MusicVolume"));
			MusicVolume->SetDataDisplayName(FText::FromString(TEXT("Music Volume")));
			MusicVolume->SetDescriptionRichText(FText::FromString(TEXT("This is description for Music volume")));
			MusicVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			MusicVolume->SetOutputValueRange(TRange<float>(0.f, 2.f));
			MusicVolume->SetSliderStepSize(0.01f);
			MusicVolume->SetDefaultValueFromString(LexToString(1.f));
			MusicVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
			MusicVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			MusicVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetMusicVolume));
			MusicVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetMusicVolume));
			MusicVolume->SetShouldApplySettingsImmediately(true);
			
			VolumeSettingsCollection->AddChildListData(MusicVolume);
		}
		
		{
			UListDataObject_Scalar* TestItem = NewObject<UListDataObject_Scalar>();
			TestItem->SetDataId(FName("TestItem"));
			TestItem->SetDataDisplayName(FText::FromString(TEXT("Test Item")));
			TestItem->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			TestItem->SetOutputValueRange(TRange<float>(0.f, 2.f));
			TestItem->SetSliderStepSize(0.01f);
			TestItem->SetDefaultValueFromString(LexToString(1.f));
			TestItem->SetDisplayNumericType(ECommonNumericType::Percentage);
			TestItem->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			
			TestItem->SetShouldApplySettingsImmediately(true);
			
			VolumeSettingsCollection->AddChildListData(TestItem);
		}
	}

	RegisteredOptionsTabCollections.Add(AudioTabCollection);
}

void UOptionsDataRegistry::InitVideoCollectionTab()
{
	UListDataObject_Collection* VideoTabCollection = NewObject<UListDataObject_Collection>();
	VideoTabCollection->SetDataId(FName("VideoTabCollection"));
	VideoTabCollection->SetDataDisplayName(FText::FromString(TEXT("Video")));
	
	UListDataObject_StringEnum* CreatedWindowMode = nullptr;

	//Display Category
	{
		UListDataObject_Collection* DisplayCategoryCollection = NewObject<UListDataObject_Collection>();
		DisplayCategoryCollection->SetDataId(FName("DisplayCategoryCollection"));
		DisplayCategoryCollection->SetDataDisplayName(FText::FromString(TEXT("Display")));
		VideoTabCollection->AddChildListData(DisplayCategoryCollection);
		
		FOptionsDataEditConditionDescriptor PackagedBuildOnlyCondition;
		
		PackagedBuildOnlyCondition.SetEditConditionFunc(
			[]()-> bool
			{
				const bool bIsEditor = GIsEditor || GIsPlayInEditorWorld;
				
				return !bIsEditor;
			}	
		);
		
		PackagedBuildOnlyCondition.SetDisabledRichReason(TEXT("\n\n<Disabled>This option is only available in packaged builds.</>"));
		
		//Window Mode
		{
			UListDataObject_StringEnum* WindowMode = NewObject<UListDataObject_StringEnum>();
			WindowMode->SetDataId(FName("WindowMode"));
			WindowMode->SetDataDisplayName(FText::FromString(TEXT("Window Mode")));
			WindowMode->AddEnumOption(EWindowMode::Fullscreen, FText::FromString(TEXT("Fullscreen")));
			WindowMode->AddEnumOption(EWindowMode::Windowed, FText::FromString(TEXT("Windowed")));
			WindowMode->AddEnumOption(EWindowMode::WindowedFullscreen, FText::FromString(TEXT("Windowed Fullscreen")));
			WindowMode->SetDefaultValueFromEnumOption(EWindowMode::WindowedFullscreen);
			WindowMode->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFullscreenMode));
			WindowMode->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFullscreenMode));
			WindowMode->SetShouldApplySettingsImmediately(true);
			CreatedWindowMode = WindowMode;
			WindowMode->AddEditCondition(PackagedBuildOnlyCondition);
			DisplayCategoryCollection->AddChildListData(WindowMode);
		}
		
		//Display Resolution
		{
			UListDataObject_StringResolution* ScreenResolution = NewObject<UListDataObject_StringResolution>();
			ScreenResolution->SetDataId(FName("ScreenResolution"));
			ScreenResolution->SetDataDisplayName(FText::FromString(TEXT("Screen Resolution")));
			ScreenResolution->InitResolutionValues();
			ScreenResolution->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetScreenResolution));
			ScreenResolution->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetScreenResolution));
			ScreenResolution->SetShouldApplySettingsImmediately(true);
			ScreenResolution->AddEditCondition(PackagedBuildOnlyCondition);
			
			FOptionsDataEditConditionDescriptor WindowModeEditCondition;
			
			WindowModeEditCondition.SetEditConditionFunc(
				[CreatedWindowMode]()->bool
				{
					const bool bIsBorderlessWindow = CreatedWindowMode->GetCurrentValueAsEnum<EWindowMode::Type>() == EWindowMode::WindowedFullscreen;
					
					return !bIsBorderlessWindow;
				}
			);
			WindowModeEditCondition.SetDisabledRichReason(TEXT("\n\n<Disabled>This option is only available when the window mode is set to Windowed Fullscreen.</>"));
			WindowModeEditCondition.SetDisabledForcedStringValue(ScreenResolution->GetMaximumAllowedResolution());
			ScreenResolution->AddEditCondition(WindowModeEditCondition);
			
			ScreenResolution->AddEditDependencyData(CreatedWindowMode);
			
			DisplayCategoryCollection->AddChildListData(ScreenResolution);
		}
	}
	RegisteredOptionsTabCollections.Add(VideoTabCollection);
}

void UOptionsDataRegistry::InitControlCollectionTab()
{
	UListDataObject_Collection* ControlTabCollection = NewObject<UListDataObject_Collection>();
	ControlTabCollection->SetDataId(FName("ControlTabCollection"));
	ControlTabCollection->SetDataDisplayName(FText::FromString(TEXT("Control")));

	RegisteredOptionsTabCollections.Add(ControlTabCollection);
}
