// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DoorOpen.h"
#include "DoorActor.generated.h"

UCLASS()
class TUTURIAL_API ADoorActor : public AActor, public IDoorOpen
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoorActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	
	UPROPERTY(VisibleAnywhere, Category = "Mesh")
	class UStaticMeshComponent * Door;

	UPROPERTY(EditAnywhere, Category = "DoorTimiline")
	class UTimelineComponent* DoorTimeline;

	UPROPERTY(EditAnywhere, Category = "Doorcurve")
	class UCurveFloat* DoorCurve;

	FRotator ClosedRotation;
	FRotator OpenRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsDoorOpen;



public:

	UFUNCTION(BlueprintCallable)
	void HandleDoorProgress(float Value);

};
