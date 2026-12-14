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

	Tags.Add(FName("ActorForDestroy"));
}

// Called when the game starts or when spawned
void ATestActor::BeginPlay()
{
	Super::BeginPlay();
	// GetWorldTimerManager().SetTimer(TestRotationTimer, this, &ATestActor::TestRotateActor, 0.016f, true);
	GetWorld()->GetTimerManager().SetTimer(TestRotationTimer, this, &ATestActor::TestRotateActor, 0.016f, true);
	if (TestCollision)
	{
		TestCollision->OnComponentBeginOverlap.AddDynamic(this, &ATestActor::TestStartingOverlapEvent);
		TestCollision->OnComponentEndOverlap.AddDynamic(this, &ATestActor::TestEndingOverlapEvent);
	}
}

// Called every frame
void ATestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Green, TEXT("Tick works!"));
	}
	CheckDistance();
	// PrintHealth();
}

void ATestActor::PrintHealth()
{
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, FString::Printf(TEXT("Actor Position: %s"), *GetActorLocation().ToString()));
}


void ATestActor::TestRotateActor()
{
	// Используем реальное время кадра вместо жёстких 0.16f
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	// Поворачиваем весь актор вокруг вертикальной оси Z (Yaw)
	// AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
	AddActorLocalRotation(FRotator(RotationSpeed * DeltaTime, 0.0f, 0.0f));
}

void ATestActor::CheckDistance()
{
	ACppUnrlCourseCharacter* TestPlayerCharacter = Cast<ACppUnrlCourseCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	// FVector GetCoinLocation = GetActorLocation();
	if (TestPlayerCharacter != nullptr && GetDistanceTo(TestPlayerCharacter) < 200.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TestRotationTimer);
		UE_LOG(LogTemp, Warning, TEXT("Player is within 200 units of the TestActor. Stopping rotation. Warning."));
		UE_LOG(LogTemp, Display, TEXT("Player is within 200 units of the TestActor. Stopping rotation. Display."));
	}
	else
	{
		TestRotateActor();
	}
}

void ATestActor::TestStartingOverlapEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor->IsA<ACppUnrlCourseCharacter>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Overlap event: %s"), *OtherActor->GetName()));	
		ACppUnrlCourseCharacter* TestPlayerCharacter = Cast<ACppUnrlCourseCharacter>(OtherActor);
		if(TestPlayerCharacter != nullptr && TestPlayerCharacter->TestCoinWidget)
		{
			TestPlayerCharacter->TestCoinWidget->CoinCount++;
		}
		if (Implements<UTestInterface>())
		{
			ITestInterface::Execute_TestDestroyActor(this);
		}
	}
}

void ATestActor::TestEndingOverlapEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor->IsA<ACppUnrlCourseCharacter>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("End Overlap")));
	}
}
