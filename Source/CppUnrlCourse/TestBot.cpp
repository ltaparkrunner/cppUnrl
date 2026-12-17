// (C)Make your game!


#include "TestBot.h"
#include "NavigationSystem.h"
#include "AIController.h"
#include "CppUnrlCourseCharacter.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ATestBot::ATestBot()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ATestBot::BeginPlay()
{
	Super::BeginPlay();
	TestPlayerCharacter = Cast<ACppUnrlCourseCharacter>(UGameplayStatics::GetPlayerCharacter(/*GetWorld()*/this, 0));
	GetWorldTimerManager().SetTimer(TestPauseTimerHandle, this, &ATestBot::TestMoveToRandomLocation, 1.0f, false);
	GetWorldTimerManager().SetTimer(TestCheckDistanceTimerHandle, this, &ATestBot::TestCheckDistanceToPlayer, 0.2f, true);
}

void ATestBot::TestMoveToRandomLocation()
{
	if (bTestIsChasing)
	{
		return;
	}
	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSystem)
	{
		return;
	}
	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}
	FNavLocation RandomPoint;
	bool bFound = NavSystem->GetRandomReachablePointInRadius(GetActorLocation(), TestPatrolRadius, RandomPoint);
	if (bFound)
	{
		AIController->MoveToLocation(RandomPoint.Location);
		GetWorldTimerManager().SetTimer(TestPauseTimerHandle, this, &ATestBot::TestMoveToRandomLocation, 3.0f, false);
	}
	else
	{
		GetWorldTimerManager().SetTimer(TestPauseTimerHandle, this, &ATestBot::TestMoveToRandomLocation, 1.0f, false); 
	}
}

void ATestBot::TestChasePlayer()
{
	if (!TestPlayerCharacter || bTestIsChasing)	
	{
		return;
	}
	//Get the AI Controller
	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}
	// Move to the player character's location
	AIController->MoveToActor(TestPlayerCharacter);
	// Going on chase the player character
	GetWorldTimerManager().SetTimer(TestPauseTimerHandle, this, &ATestBot::TestChasePlayer, 0.5f, false);
}

void ATestBot::TestCheckDistanceToPlayer()
{
	if (!TestPlayerCharacter)
	{
		return;
	}
	// Get the AI Controller
	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}
	// Calculate the distance to the player character
	float DistanceToPlayer = FVector::Dist(GetActorLocation(), TestPlayerCharacter->GetActorLocation());
	// Check if the distance is less than the chase distance and if the bot is not already chasing the player
	if (DistanceToPlayer <= TestChaseDistance && !bTestIsChasing)
	{
		bTestIsChasing = true;
		GetWorldTimerManager().ClearTimer(TestPauseTimerHandle);
		TestChasePlayer();
	}
	else if (DistanceToPlayer >= TestChaseDistance && bTestIsChasing)
	{
		bTestIsChasing = false;
		// GetWorldTimerManager().ClearTimer(TestPauseTimerHandle);
		AIController->StopMovement();
		TestMoveToRandomLocation();
	}
}

// Called every frame
void ATestBot::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ATestBot::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

