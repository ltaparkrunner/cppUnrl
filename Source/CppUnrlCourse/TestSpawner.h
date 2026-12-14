// (C)Make your game!

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "TestSpawner.generated.h"

UCLASS()
class CPPUNRLCOURSE_API ATestSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATestSpawner();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
	UBoxComponent* TestSpawnBox;
	FTimerHandle TestSpawnTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AActor> TestSpawnThisActor;
	// ConstructorHelpers::FClassFinder<AActor> TestSpawnThisActor(TEXT("/Game/Blueprints/BP_TestCube"));

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void TestSpawnActorFunc();
};
