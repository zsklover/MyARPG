// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include <AbilitySystem/RPGAbilitySystemComponent.h>
#include "RPGGameplayAbility.generated.h"

class URPGAbilitySystemComponent;
class UPawnCombatComponentBase;
class RPGGameplayAbility;

UENUM(BlueprintType)
enum class ERPGAbilityActivationPolicy : uint8
{
	OnTriggered,
	OnGiven
};
/**
 * 
 */
UCLASS()
class MYRPG_API URPGGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	 
protected:
	//~ Begin UGameplayAbility Interface.
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface

	UPROPERTY(EditDefaultsOnly, Category = "RPGAbility")
	ERPGAbilityActivationPolicy AbilityActivationPolicy = ERPGAbilityActivationPolicy::OnTriggered;

	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	UPawnCombatComponentBase* GetPawnCombatComponentFromActorInfo() const;

	UFUNCTION(BlueprintPure, Category = "RPG|Ability")
	URPGAbilitySystemComponent* GetURPGAbilitySystemComponentActorInfo() const;

};
