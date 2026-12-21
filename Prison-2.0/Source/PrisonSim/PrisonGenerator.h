// PrisonGenerator.h — процедурная генерация тюрьмы: двор, стены, камеры

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PrisonGenerator.generated.h"

class UStaticMesh;

UCLASS()
class PRISONSIM_API APrisonGenerator : public AActor
{
	GENERATED_BODY()

public:
	APrisonGenerator();

	UPROPERTY(EditAnywhere, Category="Layout")
	int32 CellsX = 4; // камеры по X

	UPROPERTY(EditAnywhere, Category="Layout")
	int32 CellsY = 3; // камеры по Y

	UPROPERTY(EditAnywhere, Category="Layout")
	float CellSize = 400.0f; // размер камеры, см

	UPROPERTY(EditAnywhere, Category="Layout")
	float WallHeight = 300.0f;

	// Меши — можно заменить в редакторе, по умолчанию берутся из /Engine/BasicShapes
	UPROPERTY(EditAnywhere, Category="Meshes")
	UStaticMesh* WallMesh = nullptr;

	UPROPERTY(EditAnywhere, Category="Meshes")
	UStaticMesh* FloorMesh = nullptr;

	UPROPERTY(EditAnywhere, Category="Meshes")
	UStaticMesh* BedMesh = nullptr;

	UPROPERTY(EditAnywhere, Category="Meshes")
	UStaticMesh* ToiletMesh = nullptr;

	UFUNCTION(BlueprintCallable, Category="Prison")
	void GeneratePrison();

protected:
	virtual void BeginPlay() override;

private:
	void BuildWalls();
	void BuildFloors();
	void BuildCells();
	void PlaceStaticMesh(UStaticMesh* Mesh, const FVector& Location, const FRotator& Rotation, const FVector& Scale);
};
