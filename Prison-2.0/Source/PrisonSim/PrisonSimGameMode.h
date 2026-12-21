// PrisonSimGameMode.h — игровой режим: экономика, время, события

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PrisonSimGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDayChanged, int32, Day, float, Funds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRiotStarted, int32, RiotersCount, float, TotalFrustration);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEscaped, AActor*, Prisoner);

UCLASS()
class PRISONSIM_API APrisonSimGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APrisonSimGameMode();

	// --- Экономика ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Economy")
	float StartFunds = 50000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Economy")
	float DailyGrant = 2500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Economy")
	float GuardSalary = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Economy")
	float EscapeFine = 2000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Economy")
	float Funds = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Economy")
	int32 CurrentDay = 1;

	// --- Состояние бунта ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Riot")
	int32 RiotersCount = 0;

	// --- События ---
	UPROPERTY(BlueprintAssignable, Category="Events")
	FOnDayChanged OnDayChanged;

	UPROPERTY(BlueprintAssignable, Category="Events")
	FOnRiotStarted OnRiotStarted;

	UPROPERTY(BlueprintAssignable, Category="Events")
	FOnEscaped OnEscaped;

	// --- API для других систем ---
	void AddFunds(float Amount);
	bool TrySpendFunds(float Amount);
	void RegisterEscaped();
	void RegisterRioter(bool bJoining);
	void HireGuard();
	void FireGuard();

	float GetFunds() const { return Funds; }
	int32 GetDay() const { return CurrentDay; }
	int32 GetGuardCount() const { return GuardCount; }

protected:
	virtual void BeginPlay() override;

private:
	int32 GuardCount = 0;
	FTimerHandle DayTimerHandle;
	float SecondsPerDay = 120.0f;

	void ProcessNewDay();
};
