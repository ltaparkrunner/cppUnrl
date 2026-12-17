// (C)Make your game!

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TestBot.generated.h"

UCLASS()
class CPPUNRLCOURSE_API ATestBot : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATestBot();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void TestMoveToRandomLocation();
	void TestChasePlayer();
	void TestCheckDistanceToPlayer();
	FTimerHandle TestPauseTimerHandle;
	FTimerHandle TestCheckDistanceTimerHandle;

	UPROPERTY(EditAnywhere)
	float TestPatrolRadius = 1000.0f;
	UPROPERTY(EditAnywhere)
	float TestChaseDistance = 500.0f;

	class ACppUnrlCourseCharacter* TestPlayerCharacter;
	bool bTestIsChasing = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
