// Fill out your copyright notice in the Description page of Project Settings.


#include "TestActor.h"
#include <iostream>

// Sets default values
ATestActor::ATestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TestCollision = CreateDefaultSubobject<USphereComponent>(TEXT("TestSphereCollision"));
	RootComponent = TestCollision;

	TestMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TestMeshComponent"));	
	TestMeshComponent->SetupAttachment(RootComponent);

	TestSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("TestSpringArm"));
	// TestSpringArm->SetupAttachment(RootComponent);
	TestSpringArm->TargetArmLength = 500.0f; // The camera follows at this distance behind the character
	// TestSpringArm->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	TestCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TestCameraComponent"));
	TestCameraComponent->SetupAttachment(TestSpringArm, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation

	static ConstructorHelpers::FObjectFinder<UStaticMesh> TestMeshAsset(TEXT("StaticMesh'/Game/Fab/BitCoin/bitcoin/StaticMeshes/bitcoin.bitcoin'"));
	TestMeshComponent->SetStaticMesh(TestMeshAsset.Object);
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ATestActor::BeginPlay()
{
	Super::BeginPlay();
	// GetWorldTimerManager().SetTimer(TestRotationTimer, this, &ATestActor::TestRotateActor, 0.016f, true);
	GetWorld()->GetTimerManager().SetTimer(TestRotationTimer, this, &ATestActor::TestRotateActor, 0.016f, true);
}

// Called every frame
void ATestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Green, TEXT("Tick works!"));
	}
	// TestRotateActor();
}

void ATestActor::PrintHealth()
{
	std::cout << "Health: " << Health << std::endl;
}

/*
void ATestActor::TestRotateActor()
{
	FRotator NewRotation = TestMeshComponent->GetRelativeRotation();
	NewRotation.Yaw += RotationSpeed * 0.16f;
	TestMeshComponent->SetRelativeRotation(NewRotation);
	// SetActorRotation(NewRotation);
}
*/

void ATestActor::TestRotateActor()
{
	// Используем реальное время кадра вместо жёстких 0.16f
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	// Поворачиваем весь актор вокруг вертикальной оси Z (Yaw)
	// AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	AddActorLocalRotation(FRotator(RotationSpeed * DeltaTime, 0.0f, 0.0f));
}