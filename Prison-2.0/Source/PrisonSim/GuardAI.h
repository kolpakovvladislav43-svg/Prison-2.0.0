// GuardAI.h — охранник: патруль, тревога, подавление бунта

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GuardAI.generated.h"

class APrisonerAI;

UCLASS()
class PRISONSIM_API AGuardAI : public ACharacter
{
	GENERATED_BODY()

public:
	AGuardAI();

	enum class EGuardState : uint8
	{
		OffDuty,    // в казарме
		Patrol,     // патруль
		RushToRiot, // бег к очагу по тревоге
		Subduing,   // подавление бунта
		Escorting   // конвоирование (заготовка под карцер, стадия 4)
	};

	// Патрульные точки задаются в редакторе
	UPROPERTY(EditAnywhere, Category="Patrol")
	TArray<AActor*> PatrolPoints;

	UPROPERTY(VisibleAnywhere, Category="State")
	EGuardState GuardState = EGuardState::OffDuty;

	UPROPERTY(EditAnywhere, Category="Suppression")
	float SuppressionRadius = 220.0f;

	UPROPERTY(EditAnywhere, Category="Suppression")
	float SuppressionAmount = 12.0f;

	UPROPERTY(EditAnywhere, Category="Suppression")
	float SuppressionInterval = 0.8f;

	// Настройки скорости
	UPROPERTY(EditAnywhere, Category="Movement")
	float PatrolSpeed = 160.0f;

	UPROPERTY(EditAnywhere, Category="Movement")
	float AlarmSpeed = 380.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float SuppressionClock = 0.0f;
	int32 PatrolIndex = 0;
	APrisonerAI* CurrentRiotTarget = nullptr;

	void StartPatrol();
	void FindRiotTarget();
	void SubdueTarget();
	APrisonerAI* FindNearestRioter();
};
