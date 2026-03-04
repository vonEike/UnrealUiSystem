// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/OptionsDataRegistry.h"

#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Collection.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_String.h"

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
	
	return FoundTabCollection->GetAllChildListData();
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
		GameDifficulty->SetDataDisplayName(FText::FromString(TEXT("Game Difficulty")));
		GameDifficulty->AddDynamicOption(TEXT("EASY"),FText::FromString(TEXT("EASY")));
		GameDifficulty->AddDynamicOption(TEXT("MEDIUM"),FText::FromString(TEXT("MEDIUM")));
		GameDifficulty->AddDynamicOption(TEXT("HARD"),FText::FromString(TEXT("HARD")));
		
		GameplayTabCollection->AddChildListData(GameDifficulty);
	}

	//Save Options Tab
	{
		UListDataObject_String* SaveOptions = NewObject<UListDataObject_String>();
		SaveOptions->SetDataId(FName("SaveOptions"));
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

	RegisteredOptionsTabCollections.Add(AudioTabCollection);
}

void UOptionsDataRegistry::InitVideoCollectionTab()
{
	UListDataObject_Collection* VideoTabCollection = NewObject<UListDataObject_Collection>();
	VideoTabCollection->SetDataId(FName("VideoTabCollection"));
	VideoTabCollection->SetDataDisplayName(FText::FromString(TEXT("Video")));

	RegisteredOptionsTabCollections.Add(VideoTabCollection);
}

void UOptionsDataRegistry::InitControlCollectionTab()
{
	UListDataObject_Collection* ControlTabCollection = NewObject<UListDataObject_Collection>();
	ControlTabCollection->SetDataId(FName("ControlTabCollection"));
	ControlTabCollection->SetDataDisplayName(FText::FromString(TEXT("Control")));

	RegisteredOptionsTabCollections.Add(ControlTabCollection);
}
