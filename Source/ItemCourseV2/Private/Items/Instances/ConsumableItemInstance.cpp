// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Instances/ConsumableItemInstance.h"

#include "Items/ItemSystemLogging.h"
#include "Items/Assets/ConsumableItemDefinition.h"
#include "Items/Assets/Effects/ConsumableItemEffects.h"
#include "Kismet/GameplayStatics.h"

bool UConsumableItemInstance::ConsumeItem_Implementation(AActor* TargetActor)
{
	if (!TargetActor)
	{
		UE_LOGFMT(ItemLogging, Error, "Invalid Target Actor");
		return false;
	}
	if (StackSize < 0)
	{
		UE_LOGFMT(ItemLogging, Error, "Invalid Stack Size : {0}", StackSize);
		return false;
	}
	
	UConsumableItemDefinition* ConsumableItemDefinition = Cast<UConsumableItemDefinition>(ItemDefinition);
	
	if (!ConsumableItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Cast is unsuccessful. Invalid Consumable Item Definition");
		return false;
	}
	for (auto ConsumableItemEffect : ConsumableItemDefinition->OnConsumeEffects)
	{
		if (!ConsumableItemEffect)
		{
			UE_LOGFMT(ItemLogging, Error, "Consumable Item effec is invalid. Cannot cansume item");	
		}
		
		ConsumableItemEffect->ApplyConsumeEffect(TargetActor, this);
		if (ConsumableItemEffect->OnConsumeSoundEffect)
		{
			UGameplayStatics::PlaySound2D(TargetActor, ConsumableItemEffect->OnConsumeSoundEffect);
		}
	}
	return true;
}
