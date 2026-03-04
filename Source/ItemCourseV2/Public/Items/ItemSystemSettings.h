// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "ItemSystemSettings.generated.h"

class ASpawnedItemActor;
/**
 * 
 */
UCLASS(Config = "Game", DefaultConfig, meta=(DisplayConfig = "Item System Settings"))
class ITEMCOURSEV2_API UItemSystemSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, meta=(DisplayConfig = "Item Drop Class"))
	TSubclassOf<ASpawnedItemActor> DefaultSpawnItemClass;
};
