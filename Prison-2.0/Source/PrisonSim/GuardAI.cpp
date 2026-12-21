// GuardAI.cpp — поведение охранника

#include "GuardAI.h"
#include "PrisonerAI.h"
#include "GameFramework/CharacterMovementComponent.h"

AGuardAI::AGuardAI()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGuardAI::BeginPlay()
{
	Super::BeginPlay();

	// Стартовая позиция — сразу в патруль
	StartPatrol();
}

void AGuardAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Поиск бунтующих поблизости
	APrisonerAI* Rioter = FindNearestRioter();

	if (Rioter)
	{
		GuardState = EGuardState::RushToRiot;

		// Бежим к очагу бунта
		const float Distance = FVector::Dist(GetActorLocation(), Rioter->GetActorLocation());
		if (Distance <= SuppressionRadius)
		{
			GuardState = EGuardState::Subduing;
			CurrentRiotTarget = Rioter;

			SuppressionClock += DeltaTime;
			if (SuppressionClock >= SuppressionInterval)
			{
				SuppressionClock = 0.0f;
				SubdueTarget();
			}
		}
		else
		{
			// Двигаемся к бунтующему
			UCharacterMovementComponent* Move = GetCharacterMovement();
			if (Move)
			{
				Move->MaxWalkSpeed = AlarmSpeed;
			}
			const FVector Direction = (Rioter->GetActorLocation() - GetActorLocation()).GetSafeNormal();
			AddMovementInput(Direction);
		}
	}
	else if (GuardState != EGuardState::Patrol)
	{
		// Бунт подавлен — возвращаемся к патрулю
		StartPatrol();
	}
}

void AGuardAI::StartPatrol()
{
	GuardState = EGuardState::Patrol;
	CurrentRiotTarget = nullptr;

	UCharacterMovementComponent* Move = GetCharacterMovement();
	if (Move)
	{
		Move->MaxWalkSpeed = PatrolSpeed;
	}

	// Движемся к следующей патрульной точке, если есть куда
	if (PatrolPoints.Num() > 0)
	{
		AActor* Target = PatrolPoints[PatrolIndex % PatrolPoints.Num()];
		const FVector Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		AddMovementInput(Direction);

		if (FVector::Dist(GetActorLocation(), Target->GetActorLocation()) < 100.0f)
		{
			PatrolIndex++;
		}
	}
}

APrisonerAI* AGuardAI::FindNearestRioter()
{
	APrisonerAI* Best = nullptr;
	float BestDist = SuppressionRadius * 2.0f;

	for (TActorIterator<APrisonerAI> It(GetWorld()); It; ++It)
	{
		APrisonerAI* Prisoner = *It;
		if (Prisoner && Prisoner->IsRioting() && !Prisoner->IsIncapacitated())
		{
			const float Distance = FVector::Dist(GetActorLocation(), Prisoner->GetActorLocation());
			if (Distance < BestDist)
			{
				BestDist = Distance;
				Best = Prisoner;
			}
		}
	}
	return Best;
}

void AGuardAI::SubdueTarget()
{
	if (!CurrentRiotTarget || CurrentRiotTarget->IsIncapacitated())
	{
		CurrentRiotTarget = nullptr;
		return;
	}

	// Гасим фрустрацию — за несколько тиков бунт стихает
	CurrentRiotTarget->ApplySuppression(SuppressionAmount);
}
