// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RPGEnumTypes.h"
#include "RPGFunctionLibrary.generated.h"

class URPGAbilitySystemComponent;
class UPawnCombatComponentBase;


/**
 * 
 */
UCLASS()
class MYRPG_API URPGFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static URPGAbilitySystemComponent* NativeGetRPGASCFromActor(AActor* InActor);
	
	UFUNCTION(BlueprintCallable,Category = "RPG|FunctionLibrary")
	static void AddGameplayTagToActorIfNone(AActor* InActor, FGameplayTag TagToAdd);

	UFUNCTION(BlueprintCallable, Category = "RPG|FunctionLibrary")
	static void RemoveGameplayFromActorIfFound(AActor* InActor, FGameplayTag TagToRemove);

	static bool NativeDoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck);

	UFUNCTION(BlueprintCallable, Category = "RPG|FunctionLibrary",meta = (DisplayName = "Does Actor Have Tag",ExpandEnumAsExecs = "OutConfirmType"))
	static void BP_DoesActorHaveTag(AActor* InActor, FGameplayTag TagToCheck, ERPGConfirmType& OutConfirmType);

	static UPawnCombatComponentBase* NativeGetPawnCombatComponentBaseFromActor(AActor* InActor);

	UFUNCTION(BlueprintCallable, Category = "RPG|FunctionLibrary", meta = (DisplayName = "Get Pawn Combat Component Base From Actor", ExpandEnumAsExecs = "OutValidType"))
	static UPawnCombatComponentBase* BP_GetPawnCombatComponentBaseFromActor(AActor* InActor, ERPGValidType& OutValidType);
};
