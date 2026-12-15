// Copyright Epic Games, Inc. All Rights Reserved.

#include "CppUnrlCourseCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "InputActionValue.h"
#include "CppUnrlCourse.h"

ACppUnrlCourseCharacter::ACppUnrlCourseCharacter()
{
	TestAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("TestAudio"));
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void ACppUnrlCourseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACppUnrlCourseCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ACppUnrlCourseCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACppUnrlCourseCharacter::Look);

		// Destroy Actor
		EnhancedInputComponent->BindAction(DestroyTestActor, ETriggerEvent::Started, this, &ACppUnrlCourseCharacter::DestroyEvent);
	}
	else
	{
		UE_LOG(LogCppUnrlCourse, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ACppUnrlCourseCharacter::DestroyEvent(const FInputActionValue& Value)
{
	// input is a boolean
	//bool bPressed = Value.Get<bool>();
	//if (bPressed)
	//{
		Destroy();
	//}
}

void ACppUnrlCourseCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ACppUnrlCourseCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ACppUnrlCourseCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ACppUnrlCourseCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ACppUnrlCourseCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ACppUnrlCourseCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void ACppUnrlCourseCharacter::TestDestroyActor_Implementation()
{}

void ACppUnrlCourseCharacter::TestLineTrace()
{
	// starting and final points of the line trace
	FVector StartLocation = GetActorLocation();
	FVector EndLocation = StartLocation + (GetActorForwardVector() * 200.0f);

	// Trace parameters
	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this); // Ignore the character itself

	// Creation of the line trace
	bool bHit = GetWorld()->LineTraceSingleByObjectType(HitResult, StartLocation, EndLocation, FCollisionObjectQueryParams(ECollisionChannel::ECC_WorldDynamic), CollisionParams);

/*
	bool Hit = UKismetSystemLibrary::SphereTraceSingleForObjects(GetWorld(),
		StartLocation,
		EndLocation,
		10.0f, // Sphere radius
		TArray<TEnumAsByte<EObjectTypeQuery>>{ EObjectTypeQuery::ObjectTypeQuery1 }, // Object types to trace against
		false, // Trace complex
		TArray<AActor*>(), // Actors to ignore
		EDrawDebugTrace::ForDuration, // Draw debug trace
		HitResult,
		true // Ignore self
	);
*/

	// verify if the line trace hit something

	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor != nullptr && HitActor->ActorHasTag(FName("ActorForDestroy")))
		{
			HitActor->Destroy();
		}
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 5.0f, 0.f, 3.0f);
	}
	else
	{
		DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Green, false, 5.0f, 0.f, 3.0f);
	}
}

void ACppUnrlCourseCharacter::TestPlaySound(float SoundVolume, float SoundPitch)
{
	if (TestAudio)
	{
		TestAudio->SetVolumeMultiplier(SoundVolume);
		TestAudio->SetPitchMultiplier(SoundPitch);
		TestAudio->Activate(); // Ensure the audio component is active
		TestAudio->Play();
		// TestAudio->SetSound(point_to_sound track);
		// UGameplayStatics::PlaySoundAtLocation(this, TestAudio->Sound, GetActorLocation(), SoundVolume, SoundPitch);
	}
}

void ACppUnrlCourseCharacter::TestStopSound()
{
	if (TestAudio && TestAudio->IsPlaying())
	{
		TestAudio->Stop();
	}
}

void ACppUnrlCourseCharacter::TestPlayAnimationFunc(UAnimationAsset* TestAnimAsset)
{
	if (TestAnimAsset && GetMesh())
	{
		GetMesh()->PlayAnimation(TestAnimAsset, false);
	}
}

void ACppUnrlCourseCharacter::TestPlayMontageFunc(UAnimMontage* TestMontageAsset)
{
	if (TestMontageAsset && GetMesh())
	{
		PlayAnimMontage(TestMontageAsset, 1.0f, FName("DefaultStart"));
		TestMontageAsset->GetPlayLength();
		// StopAnimMontage(TestMontageAsset);

		//GetMesh()->GetAnimInstance()->Montage_IsPlaying(TestMontageAsset);
		//GetMesh()->GetAnimInstance()->Montage_Play(TestMontageAsset);
		// GetActorForwardVector()
		// GetVelocity

	}
}

void ACppUnrlCourseCharacter::BeginPlay()
{
	Super::BeginPlay();

	TestCoinWidget = CreateWidget<UTestCoinCollectorWidget>(GetWorld(), TestWidgetRef);
	TestCoinWidget->AddToViewport();
	//if (TestCoinWidget->IsInViewport())
	//{
	//	TestCoinWidget->SetVisibility(ESlateVisibility::Visible);
	//	TestCoinWidget->RemoveFromParent();
	//}
}
