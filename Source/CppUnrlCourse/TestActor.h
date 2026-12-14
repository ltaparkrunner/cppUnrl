// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SphereComponent.h"
#include "CppUnrlCourseCharacter.h"
#include "TestInterface.h"
#include "Kismet/GameplayStatics.h"
#include "TestActor.generated.h"


UCLASS()
class CPPUNRLCOURSE_API ATestActor : public AActor, public ITestInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATestActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TankInfo")
	float Health = 100.0f;

	UFUNCTION(BlueprintCallable, Category = "TankInfo")
	void PrintHealth();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* TestMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UCameraComponent* TestCameraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USpringArmComponent* TestSpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USphereComponent* TestCollision;

	FTimerHandle TestRotationTimer;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rotation")
	float RotationSpeed = 45.0f; // Degrees per second

	UFUNCTION(BlueprintCallable, Category = "Rotation")
	void TestRotateActor();

	UFUNCTION(BlueprintCallable, Category = "Distance")
	void CheckDistance();

	UFUNCTION()
	void TestStartingOverlapEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void TestEndingOverlapEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};

USTRUCT(BlueprintType)
struct FForeverStruct
{
	GENERATED_BODY()
};