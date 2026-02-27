#pragma once
#include "CoreMinimal.h"
#include "CellStruct.generated.h"

// New Rule with attached data
USTRUCT(BlueprintType)
struct FCell
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	int32 GCost;
	UPROPERTY(EditAnywhere)
	int32 HCost;
	UPROPERTY(EditAnywhere)
	int32 FCost;
	UPROPERTY(EditAnywhere)
	FIntPoint ParentCell;
};