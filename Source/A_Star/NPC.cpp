// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ANPC::ANPC()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ANPC::BeginPlay()
{
	Super::BeginPlay();
	
	AStarGrid = (AAStarGrid*)UGameplayStatics::GetActorOfClass(GetWorld(), AAStarGrid::StaticClass());

	// Checks if A* Grid was found
	if (AStarGrid)
	{
		FIntPoint NPCLocationOnGrid = AStarGrid->VectorToGrid(GetActorLocation());

		// Find the path to a random location
		Path = AStarGrid->FindPath(NPCLocationOnGrid, FIntPoint(FMath::RandRange(-20, 20), FMath::RandRange(-20, 20)));

		// Sets the first target location to move to
		if (!Path.IsEmpty()) TargetLocation = FVector(Path[CurrentPathPointIndex]) * AStarGrid->CellSize;
	}
}

// Called every frame
void ANPC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if the path is valid
	if (!Path.IsEmpty())
	{
		// Calculate the new location using Lerp
		FVector NewLocation = FMath::VInterpConstantTo(GetActorLocation(), TargetLocation, DeltaTime, MovementSpeed);

		// Set the NPC's new location
		SetActorLocation(NewLocation);

		// Check if it has reached its destination, and continue on to the next point if so
		if (FVector::Distance(NewLocation, TargetLocation) < 10.0f)
		{
			++CurrentPathPointIndex;
			if (Path.IsValidIndex(CurrentPathPointIndex)) TargetLocation = FVector(Path[CurrentPathPointIndex]) * AStarGrid->CellSize;
		}
	}
}

