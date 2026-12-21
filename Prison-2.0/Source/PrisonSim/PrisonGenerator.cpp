// PrisonGenerator.cpp — генерация тюрьмы: двор, стены, камеры

#include "PrisonGenerator.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

APrisonGenerator::APrisonGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void APrisonGenerator::BeginPlay()
{
	Super::BeginPlay();
	GeneratePrison();
}

void APrisonGenerator::GeneratePrison()
{
	if (!WallMesh || !FloorMesh)
	{
		// Дефолтные меши движка — чтобы работало "из коробки"
		static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
		static ConstructorHelpers::FObjectFinderOptional<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));

		if (!WallMesh)   WallMesh = CubeMesh.Get();
		if (!FloorMesh)  FloorMesh = PlaneMesh.Get();
		if (!BedMesh)    BedMesh = CubeMesh.Get();
		if (!ToiletMesh) ToiletMesh = CubeMesh.Get();
	}

	BuildFloors();
	BuildWalls();
	BuildCells();
}

void APrisonGenerator::BuildFloors()
{
	// Пол двора — одна большая плоскость
	const float YardSize = FMath::Max(CellsX, CellsY) * CellSize * 2.0f;
	PlaceStaticMesh(FloorMesh, FVector(0, 0, 0), FRotator::ZeroRotator, FVector(YardSize / 100.0f, YardSize / 100.0f, 1.0f));
}

void APrisonGenerator::BuildWalls()
{
	const float YardSize = FMath::Max(CellsX, CellsY) * CellSize * 2.0f;
	const float Half = YardSize / 2.0f;

	// Четыре стены по периметру двора
	PlaceStaticMesh(WallMesh, FVector(0.0f, -Half, WallHeight / 2.0f), FRotator::ZeroRotator, FVector(YardSize / 100.0f, 0.5f, WallHeight / 100.0f));
	PlaceStaticMesh(WallMesh, FVector(0.0f,  Half, WallHeight / 2.0f), FRotator::ZeroRotator, FVector(YardSize / 100.0f, 0.5f, WallHeight / 100.0f));
	PlaceStaticMesh(WallMesh, FVector(-Half, 0.0f, WallHeight / 2.0f), FRotator(0, 90, 0),      FVector(YardSize / 100.0f, 0.5f, WallHeight / 100.0f));
	PlaceStaticMesh(WallMesh, FVector( Half, 0.0f, WallHeight / 2.0f), FRotator(0, 90, 0),      FVector(YardSize / 100.0f, 0.5f, WallHeight / 100.0f));
}

void APrisonGenerator::BuildCells()
{
	// Камеры с кроватями и туалетами, два ряда
	for (int32 X = 0; X < CellsX; X++)
	{
		for (int32 Y = 0; Y < CellsY; Y++)
		{
			const float BaseX = -CellsX * CellSize / 2.0f + X * CellSize + CellSize / 2.0f;
			const float BaseY = CellsY * CellSize / 2.0f - Y * CellSize - CellSize / 2.0f;

			// Задняя и боковая стены камеры
			PlaceStaticMesh(WallMesh, FVector(BaseX, BaseY + CellSize / 2.0f, WallHeight / 2.0f), FRotator::ZeroRotator, FVector(CellSize / 100.0f, 0.2f, WallHeight / 100.0f));
			PlaceStaticMesh(WallMesh, FVector(BaseX - CellSize / 2.0f, BaseY, WallHeight / 2.0f), FRotator(0, 90, 0),      FVector(CellSize / 100.0f, 0.2f, WallHeight / 100.0f));

			// Кровать и туалет внутри камеры
			PlaceStaticMesh(BedMesh,    FVector(BaseX + CellSize / 4.0f, BaseY + CellSize / 4.0f, 30.0f), FRotator::ZeroRotator, FVector(1.0f, 0.5f, 0.3f));
			PlaceStaticMesh(ToiletMesh, FVector(BaseX + CellSize / 4.0f, BaseY - CellSize / 4.0f, 25.0f), FRotator::ZeroRotator, FVector(0.4f, 0.4f, 0.5f));
		}
	}
}

void APrisonGenerator::PlaceStaticMesh(UStaticMesh* Mesh, const FVector& Location, const FRotator& Rotation, const FVector& Scale)
{
	if (!Mesh || !RootComponent)
	{
		return;
	}

	UStaticMeshComponent* Comp = NewObject<UStaticMeshComponent>(this);
	Comp->SetStaticMesh(Mesh);
	Comp->SetWorldLocation(Location);
	Comp->SetWorldRotation(Rotation);
	Comp->SetWorldScale3D(Scale);
	Comp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Comp->CreationMethod = EComponentCreationMethod::UserConstructionScript;
	Comp->SetupAttachment(RootComponent);
	Comp->RegisterComponent();
}
