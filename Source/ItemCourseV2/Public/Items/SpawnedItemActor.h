// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnedItemActor.generated.h"

class UItemInstance;

UCLASS()
class ITEMCOURSEV2_API ASpawnedItemActor : public AActor
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UItemInstance> ItemInstance;
	
	
public:
	
	ASpawnedItemActor();

	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable)
	void InitializeSpawn(UItemInstance* InItemInstance);
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	void OnInitialized();
	
};