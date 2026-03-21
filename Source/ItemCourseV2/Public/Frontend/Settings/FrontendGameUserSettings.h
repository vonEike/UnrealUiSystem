// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "FrontendGameUserSettings.generated.h"

UCLASS()
class ITEMCOURSEV2_API UFrontendGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
public:
	static UFrontendGameUserSettings* Get();
	
	//**** Gameplay Tab Settings ****//
	UFUNCTION()
	FString GetCurrentGameDifficulty() const {return GameDifficulty;};
	
	UFUNCTION()
	void SetCurrentGameDifficulty(const FString& InCurrentGameDifficulty) {GameDifficulty = InCurrentGameDifficulty;};
	//**** Gameplay Tab Settings ****//
	
	//**** Audio Tab Settings ****//
	UFUNCTION()
	float GetOverallVolume() const {return OverallVolume;}
	
	UFUNCTION()
	void SetOverallVolume(float InVolume);
	
	UFUNCTION()
	float GetMusicVolume() const {return MusicVolume;}
	
	UFUNCTION()
	void SetMusicVolume(float InVolume);
	//**** Audio Tab Settings ****//
	
	
	//**** Video Tab Settings ****//
	UFUNCTION()
	float GetCurrentDisplayGamma() const;
	
	UFUNCTION()
	void SetCurrentDisplayGamma(float InNewGamma);
	
	//**** Video Tab Settings ****//
	
private:
	//**** Gameplay TAB ****//
	UPROPERTY(Config)
	FString GameDifficulty;
	
	//**** Gameplay TAB ****//
	
	//**** Audio Tab ****//
	UPROPERTY(Config)
	float OverallVolume;
	
	UPROPERTY(Config)
	float MusicVolume;
	//**** Audio Tab ****//
};
