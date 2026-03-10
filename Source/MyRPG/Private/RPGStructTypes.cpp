// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGStructTypes.h"
#include "AbilitySystem/Abilities/RPGHeroGameplayAbility.h"

bool FRPGHeroAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}
