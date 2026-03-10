// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/RPGGameplayAbility.h"
#include "RPGHeroGameplayAbility.generated.h"

class ARPGHeroCharacter;
class ARPGHeroController;
/**
 * 
 */
UCLASS()
class MYRPG_API URPGHeroGameplayAbility : public URPGGameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	ARPGHeroCharacter* GetHeroCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	ARPGHeroController* GetRPGHeroControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	UHeroCombatComponent* GetHeroCombatComponentFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	FGameplayEffectSpecHandle MakeHeroDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag, int32 InCurrentComboCount);


private:
	TWeakObjectPtr<ARPGHeroCharacter> CachedRPGHeroCharacter;
	TWeakObjectPtr<ARPGHeroController> CachedRPGHeroController;
};
