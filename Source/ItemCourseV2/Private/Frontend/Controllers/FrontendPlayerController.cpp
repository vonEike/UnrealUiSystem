// Fill out your copyright notice in the Description page of Project Settings.

#include "Frontend/Controllers/FrontendPlayerController.h"

#include "Camera/CameraActor.h"
#include "Frontend/Settings/FrontendGameUserSettings.h"
#include "Kismet/GameplayStatics.h"

void AFrontendPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	TArray<AActor*> CameraActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("Default"), CameraActors);
	
	if (!CameraActors.IsEmpty())
	{
		SetViewTarget(CameraActors[0]);
	}
	UFrontendGameUserSettings* GameUserSettings = UFrontendGameUserSettings::Get();
	if (GameUserSettings->GetLastCPUBenchmarkResult() == -1 || GameUserSettings->GetLastGPUBenchmarkResult() == 1)
	{
		GameUserSettings->RunHardwareBenchmark();
		GameUserSettings->ApplyHardwareBenchmarkResults();
	}
}
