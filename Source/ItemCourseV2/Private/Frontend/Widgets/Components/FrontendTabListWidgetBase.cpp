// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Components/FrontendTabListWidgetBase.h"
#include "Editor/WidgetCompilerLog.h"
#include "Frontend/Widgets/Components/FrontendCommonButtonBase.h"

void UFrontendTabListWidgetBase::RequestRegisteredTab(const FName& InTabId, const FText& InTabDisplayName)
{
	
	RegisterTab(InTabId, TabButtonEntryWidgetClass, nullptr);
	
	if (UFrontendCommonButtonBase* FoundTabButton = Cast<UFrontendCommonButtonBase>(GetTabButtonBaseByID(InTabId)))
	{
		FoundTabButton->SetButtonText(InTabDisplayName);
	}
}

#if WITH_EDITOR
void UFrontendTabListWidgetBase::ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);

	if (!TabButtonEntryWidgetClass)
	{
		CompileLog.Error(FText::FromString(
			TEXT("The variable TabButtonEntryWidgetClass has bo valid entry") +
			GetClass()->GetName() +
			TEXT("need a valid entry widget class to function properly")
		));
	}
}
#endif