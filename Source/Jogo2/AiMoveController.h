// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AiMoveController.generated.h"


/**
 * 
 */
UCLASS()
class TUTURIAL_API AAiMoveController : public AAIController
{
	GENERATED_BODY()
	
public:
	class UNavigationSystemV1* AiNavSys;
	void MoveToTarget();

protected:
	void OnPossess(APawn* InPawn) override;
	void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;
};
