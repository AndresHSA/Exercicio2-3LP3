// Fill out your copyright notice in the Description page of Project Settings.


#include "AiMoveController.h"
#include "NavigationSystem.h"
#include "Engine/Engine.h"

void AAiMoveController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	SetPawn(InPawn);


	AiNavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	MoveToTarget();
}


void AAiMoveController::MoveToTarget()
{
	if (AiNavSys != nullptr)
	{
		if(GetPawn() != nullptr)
		{
			FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);
			MoveToLocation(TargetLocation);
		}
	}

}

void AAiMoveController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Move Completed"));
}
