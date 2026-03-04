#pragma once

#include "ItemDisplayInfo.generated.h"

class ASpawnedItemActor;

USTRUCT(BlueprintType)
struct FItemDisplayInfo
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Display")
	FText Name;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Display", meta=(MultiLine))
	FText Description;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Display")
	TSoftObjectPtr<UTexture2D> IconSoftPtr = nullptr;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Display")
	TSoftObjectPtr<UStaticMesh> StaticMeshSoftPtr = nullptr;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Display")
	TSubclassOf<ASpawnedItemActor> OverrideWorldDropClass = nullptr;
};
