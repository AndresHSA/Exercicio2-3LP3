// Fill out your copyright notice in the Description page of Project Settings.


#include "Tuturial/InputPlayer/InputCharcter.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/PlayerInput.h"
#include "Camera/CameraComponent.h"
#include "Tuturial/DoorActor.h"

// Sets default values	
AInputCharcter::AInputCharcter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camara = CreateDefaultSubobject<UCameraComponent>("Camara");
	Camara->SetupAttachment(RootComponent);
	Camara->bUsePawnControlRotation = true;



}

// Called when the game starts or when spawned
void AInputCharcter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AInputCharcter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AInputCharcter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if(APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if(UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}

	if(UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AInputCharcter::Move);

		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AInputCharcter::Look);

		Input->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AInputCharcter::Jumpn);

		Input->BindAction(InteractObeject, ETriggerEvent::Triggered, this, &AInputCharcter::InteractObj);
	}	

}

void AInputCharcter::Move(const FInputActionValue& InputValue)
{
	FVector2D MoveVector = InputValue.Get<FVector2D>();

	if (IsValid(Controller))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MoveVector.Y);
		AddMovementInput(RightDirection, MoveVector.X);
	}


}

void AInputCharcter::Look(const FInputActionValue& InputValue)
{
	FVector2D LookVector = InputValue.Get<FVector2D>();

	if(IsValid(Controller))
	{
		AddControllerYawInput(LookVector.X);
		AddControllerPitchInput(LookVector.Y);
		
	} 

}

void AInputCharcter::Jumpn()
{
	ACharacter::Jump();
}


void AInputCharcter::InteractObj()
{
	if(Controller)
	{
		
		FVector Start;
		FRotator Rotation;

		Controller->GetPlayerViewPoint(Start, Rotation);

		FVector End = Start + Rotation.Vector() * 1000.f;

		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Interactcall"), *Start.ToString(), *End.ToString()));

		FHitResult HitResult;

		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 2.f);

		if(GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params))
		{
			if(AActor* HitActor = HitResult.GetActor())
			{
				if (ADoorActor* DoorActor = Cast<ADoorActor>(HitResult.GetActor()))
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("OpenDoorChamado"), *Start.ToString(), *End.ToString()));
					IDoorOpen::Execute_OpenDoor(DoorActor);
				}
			}
		}
		
	}
}


