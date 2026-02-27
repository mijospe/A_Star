// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AStarGrid.h"
#include "NPC.generated.h"

UCLASS()
class A_STAR_API ANPC : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANPC();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//void MoveToNextPathPoint();

private:
	UPROPERTY()
	TArray<FIntPoint> Path;
	UPROPERTY()
	int32 CurrentPathPointIndex;
	UPROPERTY()
	FVector TargetLocation;
	UPROPERTY(EditAnywhere)
	float MovementSpeed = 500.0f;
	UPROPERTY()
	AAStarGrid* AStarGrid;
};
