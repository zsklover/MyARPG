// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapons/RPGHeroWeapon.h"

void ARPGHeroWeapon::AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles)
{
	GrantedAbilitySpecHandles = InSpecHandles;

}

TArray<FGameplayAbilitySpecHandle> ARPGHeroWeapon::GetGrantedAbilitySpecHandles() const
{
	return GrantedAbilitySpecHandles;
}
