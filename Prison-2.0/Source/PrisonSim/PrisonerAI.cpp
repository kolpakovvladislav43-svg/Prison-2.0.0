// PrisonerAI.cpp

#include "PrisonerAI.h"
#include "PrisonSimGameMode.h"

APrisonerAI::APrisonerAI()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APrisonerAI::BeginPlay()
{
	Super::BeginPlay();
}

void APrisonerAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateNeeds(DeltaTime);
	UpdateFrustration(DeltaTime);

	if (IsRioting() && !bIncapacitated)
	{
		RiotTimer += DeltaTime;
		if (RiotTimer >= EscapeTimeout)
		{
			TryEscape();
		}
	}
	else
	{
		RiotTimer = 0.0f;
	}
}

void APrisonerAI::UpdateNeeds(float DeltaTime)
{
	// Нужды растут со временем, ограничены сверху сотней
	NeedBladder    = FMath::Min(100.0f, NeedBladder    + DeltaTime * 0.5f);
	NeedHunger     = FMath::Min(100.0f, NeedHunger     + DeltaTime * 0.4f);
	NeedFatigue    = FMath::Min(100.0f, NeedFatigue    + DeltaTime * 0.3f);
	NeedRecreation = FMath::Min(100.0f, NeedRecreation + DeltaTime * 0.3f);
	NeedFamily     = FMath::Min(100.0f, NeedFamily     + DeltaTime * 0.2f);
	NeedSafety     = FMath::Min(100.0f, NeedSafety     + DeltaTime * 0.2f);
}

void APrisonerAI::UpdateFrustration(float DeltaTime)
{
	// Каждый неудовлетворённый уровень нужды выше 70 давит на фрустрацию
	float Pressure = 0.0f;
	Pressure += FMath::Max(0.0f, NeedBladder - 70.0f) * 0.05f;
	Pressure += FMath::Max(0.0f, NeedHunger - 70.0f) * 0.05f;
	Pressure += FMath::Max(0.0f, NeedFatigue - 70.0f) * 0.04f;
	Pressure += FMath::Max(0.0f, NeedRecreation - 70.0f) * 0.04f;
	Pressure += FMath::Max(0.0f, NeedFamily - 70.0f) * 0.03f;
	Pressure += FMath::Max(0.0f, NeedSafety - 70.0f) * 0.06f;

	Frustration = FMath::Clamp(Frustration + Pressure * DeltaTime, 0.0f, 100.0f);
}

void APrisonerAI::TryEscape()
{
	if (bIncapacitated)
	{
		return;
	}

	APrisonSimGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<APrisonSimGameMode>() : nullptr;
	if (GM)
	{
		GM->RegisterEscaped();
	}

	// Зэк покидает зону: помечаем и убираем с уровня
	bIncapacitated = true;
	Destroy();
}
