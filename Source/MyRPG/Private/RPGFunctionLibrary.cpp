// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "Interfaces/PwanCombatInterface.h"

URPGAbilitySystemComponent* URPGFunctionLibrary::NativeGetRPGASCFromActor(AActor* InActor)
{
    check(InActor);

    return CastChecked<URPGAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InActor));

}

void URPGFunctionLibrary::AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd)
{
    URPGAbilitySystemComponent* ASC = NativeGetRPGASCFromActor(InActor);

    if (ASC->HasMatchingGameplayTag(TagToAdd))
    {
        ASC->AddLooseGameplayTag(TagToAdd);
    }
}

void URPGFunctionLibrary::RemoveGameplayFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove)
{
    URPGAbilitySystemComponent* ASC = NativeGetRPGASCFromActor(InActor);
    
    if (ASC->HasMatchingGameplayTag(TagToRemove))
    {
        ASC->RemoveLooseGameplayTag(TagToRemove);
    }
}

bool URPGFunctionLibrary::NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck)
{
    URPGAbilitySystemComponent* ASC = NativeGetRPGASCFromActor(InActor);

    return ASC->HasMatchingGameplayTag(TagToCheck);
}

void URPGFunctionLibrary::BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, ERPGConfirmType& OutConfirmType)
{
    OutConfirmType = NativeDoesActorHaveTag(InActor, TagToCheck) ? ERPGConfirmType::Yes : ERPGConfirmType::No;
}

UPawnCombatComponentBase* URPGFunctionLibrary::NativeGetPawnCombatComponentBaseFromActor(AActor* InActor)
{
    check(InActor);

    if (IPwanCombatInterface* PwanCombatInterface = Cast<IPwanCombatInterface>(InActor))
    {
        return PwanCombatInterface->GetPawnCombatComponent();
    }
    return nullptr;
}

UPawnCombatComponentBase* URPGFunctionLibrary::BP_GetPawnCombatComponentBaseFromActor(AActor* InActor, ERPGValidType& OutValidType)
{
    UPawnCombatComponentBase* CombatComponentBase = NativeGetPawnCombatComponentBaseFromActor(InActor);

    OutValidType = CombatComponentBase ? ERPGValidType::Valid : ERPGValidType::Invalid;
    return CombatComponentBase;
}
