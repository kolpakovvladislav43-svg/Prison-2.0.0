// PrisonerAI.h — ИИ зэка: нужды, фрустрация, бунт, побег

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PrisonerAI.generated.h"

UCLASS()
class PRISONSIM_API APrisonerAI : public ACharacter
{
	GENERATED_BODY()

public:
	APrisonerAI();

	// --- Нужды (0-100, растут со временем) ---
	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedBladder = 20.0f;    // туалет

	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedHunger = 20.0f;     // еда

	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedFatigue = 20.0f;    // сон

	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedRecreation = 20.0f; // досуг

	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedFamily = 20.0f;     // встречи и звонки

	UPROPERTY(VisibleAnywhere, Category="Needs")
	float NeedSafety = 20.0f;     // безопасность

	// --- Фрустрация и бунт ---
	UPROPERTY(VisibleAnywhere, Category="Mood")
	float Frustration = 0.0f;

	UPROPERTY(EditAnywhere, Category="Mood")
	float RiotThreshold = 85.0f;

	UPROPERTY(EditAnywhere, Category="Mood")
	float EscapeTimeout = 30.0f;  // секунд бунта до побега

	// --- Состояния ---
	UPROPERTY(VisibleAnywhere, Category="State")
	bool bIncapacitated = false;

	UPROPERTY(VisibleAnywhere, Category="State")
	bool bRiotTimerActive = false;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float RiotTimer = 0.0f;

	void UpdateNeeds(float DeltaTime);
	void UpdateFrustration(float DeltaTime);
	void TryEscape();
};

