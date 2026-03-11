// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/PawnCombatComponentBase.h"
#include "HeroCombatComponent.generated.h"

class ARPGHeroWeapon;
/**
 * 
 */
UCLASS()
class MYRPG_API UHeroCombatComponent : public UPawnCombatComponentBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	ARPGHeroWeapon* GetHeroCarriedWeaponByTag(FGameplayTag InWeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	ARPGHeroWeapon* GetHeroCurrentEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category = "RPG|Combat")
	float GetHeroCurrentEquippWeaponDamageAtLevel(float Inlevel) const;

	virtual void OnHitTarget(AActor* HitActor) override;
	virtual void OnPulledFromTarget(AActor* InteractedActor) override;
};
