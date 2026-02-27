// Fill out your copyright notice in the Description page of Project Settings.


#include "AStarGrid.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AAStarGrid::AAStarGrid()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Construction Script
void AAStarGrid::OnConstruction(const FTransform& Transform)
{
	UKismetSystemLibrary::FlushPersistentDebugLines(GetWorld());

	if (!DrawDebug) return;

	for (const FIntPoint& BlockedCell : BlockedCells)
	{
		UKismetSystemLibrary::DrawDebugBox(GetWorld(), FVector(BlockedCell) * CellSize, FVector(CellSize * 0.5), FColor::Black, FRotator::ZeroRotator, 10000000, 20);
	}
}

// Called when the game starts or when spawned
void AAStarGrid::BeginPlay()
{
	Super::BeginPlay();

	if (!DrawDebug) return;
	
	for (const FIntPoint& BlockedCell : BlockedCells)
	{
		UKismetSystemLibrary::DrawDebugBox(GetWorld(), FVector(BlockedCell) * CellSize, FVector(CellSize * 0.5), FColor::Black, FRotator::ZeroRotator, 10000000, 20);
	}
}

// Called every frame
void AAStarGrid::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

const TArray<FIntPoint> AAStarGrid::FindPath(const FIntPoint& StartPoint, const FIntPoint& EndPoint)
{
	TMap<FIntPoint, FCell> Open;
	TMap<FIntPoint, FCell> Closed;

	Open.Add(StartPoint); // Add the start point to the open list

	int32 Itteration = 0; // Counts the itterations to not get an infinite loop if no path is found

	while (!Open.IsEmpty() && Itteration < MaxItterationCount)
	{
		++Itteration;

		// Sort the Lowest FCost to the top, and highest to the bottom of the list
		Open.ValueSort([](const FCell& Cell1, const FCell& Cell2) {
			return (Cell1.FCost < Cell2.FCost);
		});

		// Gets the first key (thus the item with the lowest FCost) to be looked trough
		TArray<FIntPoint> Keys;
		Open.GetKeys(Keys);

		FIntPoint CurrentCellLocation;
		FCell CurrentCellData;

		// Checks if there are valid keys
		if (Keys.Num() > 0)
		{
			CurrentCellLocation = Keys[0]; // Get the Key (Location)
			CurrentCellData = Open.FindRef(CurrentCellLocation); // Get the value (GCost, HCost, FCost)
		}
		
		// Remove the Current cell from the Open List
		Open.Remove(CurrentCellLocation);

		// Adds the current cell to the closed cells, as it will be checked
		Closed.Add(CurrentCellLocation, CurrentCellData);

		// Is this cell the target location (end)
		if (CurrentCellLocation == EndPoint)
		{
			FIntPoint BacktrackCell = CurrentCellLocation; // Set the backtrace cell, to the current cell (should be end point)
			TArray<FIntPoint> BacktrackPath; // Create the array for the path to return

			while (BacktrackCell != StartPoint)
			{
				if (DrawDebug)
				{
					UKismetSystemLibrary::DrawDebugArrow(GetWorld(), FVector(Closed.Find(BacktrackCell)->ParentCell) * CellSize, FVector(BacktrackCell) * CellSize, 20, FColor::Green, 10000, 5);
				}

				BacktrackPath.Insert(BacktrackCell, 0); // Inserts the current backtrace cell into the first slot (reversed)
				BacktrackCell = Closed.Find(BacktrackCell)->ParentCell; // Set the backtrace cell to the parent of the current cell
			}

			return BacktrackPath;
		}

		// Loop trough all neighbors, add them to open with calculated G, H and F Cost
		for (const FIntPoint& NeighborOffset : Neighbors)
		{
			FIntPoint NeighborPosition = CurrentCellLocation + NeighborOffset; // Neighbor Location

			// Is this cell blocked or already closed, then Skip
			if (BlockedCells.Contains(NeighborPosition) || Closed.Contains(NeighborPosition)) continue;

			FCell NewCellData;
			// Get the GCost from the current cell to the Neigbor (14 for diagonal, 10 for straight, DISTANCE FUNCTION DOES NOT WORK HERE)
			int32 NewGCost = (CurrentCellLocation.X != NeighborPosition.X && CurrentCellLocation.Y != NeighborPosition.Y) ? 14 : 10;

			// This executes if this cell was already opened before, and it grabs that data
			if (Open.Contains(NeighborPosition))
			{
				// Sets the New Cell Data to the existing Opened Cell
				NewCellData = Open.FindRef(NeighborPosition);
				// If the neighbors GCost is less then the existing GCost on the cell
				if (NewGCost < NewCellData.GCost)
				{
					// Overwrite the FCost and Parent
					NewCellData.GCost = NewGCost;
					NewCellData.FCost = NewCellData.GCost + NewCellData.HCost;
					NewCellData.ParentCell = CurrentCellLocation;

					Open[NeighborPosition] = NewCellData;
				}
				else continue;
			}
			// If this cell has not been opened yet
			else
			{
				NewCellData.HCost = FVector::Distance(FVector(EndPoint), FVector(NeighborPosition));
				NewCellData.GCost = NewGCost;
				NewCellData.FCost = NewCellData.GCost + NewCellData.HCost;
				NewCellData.ParentCell = CurrentCellLocation;

				Open.Add(NeighborPosition, NewCellData);
			}
		}
	}

	return TArray<FIntPoint>();
}

const FIntPoint AAStarGrid::VectorToGrid(const FVector& InVector)
{
	return FIntPoint(FMath::TruncToInt(InVector.X / CellSize), FMath::TruncToInt(InVector.Y / CellSize));
}
