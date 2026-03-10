// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/RPGEnemyGameplayAbility.h"
#include "Character/RPGEnemyCharacter.h"

ARPGEnemyCharacter* URPGEnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
    if (!CachedRPGEnemyCharacter.IsValid())
    {
        CachedRPGEnemyCharacter = Cast<ARPGEnemyCharacter>(CurrentActorInfo->AvatarActor);
    }
    return CachedRPGEnemyCharacter.IsValid() ? CachedRPGEnemyCharacter.Get() : nullptr;
}

UEnemyCombatComponent* URPGEnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
    return GetEnemyCharacterFromActorInfo()->GetEnemyCombatComponent();
}
