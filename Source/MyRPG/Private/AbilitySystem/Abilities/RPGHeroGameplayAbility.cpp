// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/RPGHeroGameplayAbility.h"
#include "Character/RPGHeroCharacter.h"
#include "Controller/RPGHeroController.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "Tags/RPGPlayTags.h"

ARPGHeroCharacter* URPGHeroGameplayAbility::GetHeroCharacterFromActorInfo()
{
    if (!CachedRPGHeroCharacter.IsValid())
    {
        CachedRPGHeroCharacter = Cast<ARPGHeroCharacter>(CurrentActorInfo->AvatarActor);
    }
    return CachedRPGHeroCharacter.IsValid()? CachedRPGHeroCharacter.Get() : nullptr;

}

ARPGHeroController* URPGHeroGameplayAbility::GetRPGHeroControllerFromActorInfo()
{
    if (!CachedRPGHeroController.IsValid())
    {
        CachedRPGHeroController = Cast<ARPGHeroController>(CurrentActorInfo->PlayerController);
    }
    return CachedRPGHeroController.IsValid() ? CachedRPGHeroController.Get() : nullptr;

}

UHeroCombatComponent* URPGHeroGameplayAbility::GetHeroCombatComponentFromActorInfo()
{
    return GetHeroCharacterFromActorInfo()->GetHeroCombatComponent();
}

FGameplayEffectSpecHandle URPGHeroGameplayAbility::MakeHeroDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass, float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag, int32 InCurrentComboCount)
{
    check(EffectClass);

    FGameplayEffectContextHandle ContextHandle  = GetAbilitySystemComponentFromActorInfo()->MakeEffectContext();
    ContextHandle.SetAbility(this);
    ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
    ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(),GetAvatarActorFromActorInfo());

    FGameplayEffectSpecHandle EffectSpecHandle = GetAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(EffectClass, GetAbilityLevel(),ContextHandle);

    EffectSpecHandle.Data->SetSetByCallerMagnitude(
        RPGGameplayTags::Shared_SetByCaller_BaseDamage, InWeaponBaseDamage);
    
    if (InCurrentAttackTypeTag.IsValid())
    {
        EffectSpecHandle.Data->SetSetByCallerMagnitude(InCurrentAttackTypeTag,InCurrentComboCount);
    }

    return EffectSpecHandle;
}
