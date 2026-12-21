// PrisonSimGameMode.cpp

#include "PrisonSimGameMode.h"

APrisonSimGameMode::APrisonSimGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
}

void APrisonSimGameMode::BeginPlay()
{
	Super::BeginPlay();

	Funds = StartFunds;
	GuardCount = 2; // стартовый персонал

	GetWorldTimerManager().SetTimer(DayTimerHandle, this, &APrisonSimGameMode::ProcessNewDay, SecondsPerDay, true);
}

void APrisonSimGameMode::AddFunds(float Amount)
{
	Funds = FMath::Max(0.0f, Funds + Amount);
}

bool APrisonSimGameMode::TrySpendFunds(float Amount)
{
	if (Funds < Amount)
	{
		return false;
	}
	Funds -= Amount;
	return true;
}

void APrisonSimGameMode::RegisterEscaped()
{
	Funds -= EscapeFine;
	Funds = FMath::Max(0.0f, Funds);
}

void APrisonSimGameMode::RegisterRioter(bool bJoining)
{
	RiotersCount += bJoining ? 1 : -1;
	RiotersCount = FMath::Max(0, RiotersCount);

	if (RiotersCount >= 2)
	{
		OnRiotStarted.Broadcast(RiotersCount, 0.0f);
	}
}

void APrisonSimGameMode::HireGuard()
{
	if (TrySpendFunds(GuardSalary * 10))
	{
		GuardCount++;
	}
}

void APrisonSimGameMode::FireGuard()
{
	if (GuardCount > 0)
	{
		GuardCount--;
	}
}

void APrisonSimGameMode::ProcessNewDay()
{
	CurrentDay++;
	AddFunds(DailyGrant);
	Funds -= GuardSalary * GuardCount;
	Funds = FMath::Max(0.0f, Funds);

	OnDayChanged.Broadcast(CurrentDay, Funds);
}
