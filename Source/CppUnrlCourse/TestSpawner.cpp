// (C)Make your game!


#include "TestSpawner.h"

// Sets default values
ATestSpawner::ATestSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TestSpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TestSpawnBox"));
	RootComponent = TestSpawnBox;

	TestSpawnBox->SetBoxExtent(FVector(100.f, 100.f, 50.f));
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ATestSpawner::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(TestSpawnTimerHandle, this, &ATestSpawner::TestSpawnActorFunc, 5.f, true, 1.0f);
}

// Called every frame
void ATestSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATestSpawner::TestSpawnActorFunc()
{
	FVector TestBoxMin = TestSpawnBox->GetComponentLocation() - TestSpawnBox->GetScaledBoxExtent();
	FVector TestBoxMax = TestSpawnBox->GetComponentLocation() + TestSpawnBox->GetScaledBoxExtent();

	FVector TestRandomPosition = FVector(FMath::FRandRange(TestBoxMin.X, TestBoxMax.X), FMath::FRandRange(TestBoxMin.Y, TestBoxMax.Y), FMath::FRandRange(TestBoxMin.Z, TestBoxMax.Z));
	if (TestSpawnThisActor != nullptr)
	{
		AActor* TestActorForSpawn = GetWorld()->SpawnActor<AActor>(TestSpawnThisActor, TestRandomPosition, FRotator::ZeroRotator);
	}
}

