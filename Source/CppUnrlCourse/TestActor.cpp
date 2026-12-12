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
	// TestMeshAsset->LoadSynchronous();
	TestMeshComponent->SetStaticMesh(TestMeshAsset.Object);

	/*
	static ConstructorHelpers::FObjectFinder<UStaticMesh> TestMeshAsset(
		TEXT("/Script/Engine.StaticMesh'/Game/Fab/BitCoin/bitcoin/StaticMeshes/bitcoin.bitcoin'")
		// TEXT("/Game/Fab/BitCoin/bitcoin/StaticMeshes/bitcoin.bitcoin")
	);

	if (TestMeshAsset.Succeeded() && TestMeshComponent)
	{
		TestMeshComponent->SetStaticMesh(TestMeshAsset.Object);
	}

	static ConstructorHelpers::FClassFinder<UCameraComponent> TestCameraComponentClass(TEXT("/Script/Engine.CameraComponent"));
	TestCameraComponentClass.Class->GetDefaultObject<UCameraComponent>()->SetFieldOfView(90.0f);
	*/
}

// Called when the game starts or when spawned
void ATestActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATestActor::PrintHealth()
{
	std::cout << "Health: " << Health << std::endl;
}

