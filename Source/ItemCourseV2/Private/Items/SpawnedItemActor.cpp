// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/SpawnedItemActor.h"



ASpawnedItemActor::ASpawnedItemActor()
{
	PrimaryActorTick.bCanEverTick = true;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComponent");
}


void ASpawnedItemActor::BeginPlay()
{
	Super::BeginPlay();
}

void ASpawnedItemActor::InitializeSpawn(UItemInstance* InItemInstance)
{
	if (!InItemInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("InItemInstance is invalid"));
		SetLifeSpan(2.0f);
		return;
	}
	ItemInstance = InItemInstance;
	
	OnInitialized();
}



