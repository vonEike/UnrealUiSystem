#pragma once
#include "StructUtils/InstancedStruct.h"

#include "ItemInstanceSaveGame.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FItemInstanceSaveGame
{
	GENERATED_BODY()
	
	FItemInstanceSaveGame()
		: StackSize(1) 
	{}
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Id")
	FPrimaryAssetId PrimaryAssetId;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Id")
	int32 StackSize;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Id")
	FInstancedStruct CustomItemData;
	
};
