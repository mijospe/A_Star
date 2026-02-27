// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CellStruct.h"
#include "AStarGrid.generated.h"

UCLASS()
class A_STAR_API AAStarGrid : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAStarGrid();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintCallable, Category = "A*")
	const TArray<FIntPoint> FindPath(const FIntPoint& StartPoint, const FIntPoint& EndPoint);
	UFUNCTION(BlueprintPure)
	const FIntPoint VectorToGrid(const FVector& InVector);

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CellSize = 50.0f;
	UPROPERTY(EditAnywhere)
	int32 MaxItterationCount = 1000;
	UPROPERTY(EditAnywhere)
	TArray<FIntPoint> BlockedCells;
	UPROPERTY(EditAnywhere)
	bool DrawDebug;
	
	TArray<FIntPoint> Neighbors = { 
		{1,-1},  {1,0}, {1,1},
		{0,-1},		    {0,1},
		{-1,-1}, {-1,0}, {-1,1}
	};
};
