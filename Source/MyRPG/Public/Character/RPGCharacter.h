// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interfaces/PwanCombatInterface.h"
#include "RPGCharacter.generated.h"

class URPGAbilitySystemComponent;
class URPGAttributeSet;
class UDataAsset_StartUpDataBase;
UCLASS()
class MYRPG_API ARPGCharacter : public ACharacter, public IAbilitySystemInterface, public IPwanCombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ARPGCharacter();

	//~ Begin IAbilitySystemInterface Interface.
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface Interface

	//~ Begin IPwanCombatInterface Interface.
	virtual UPawnCombatComponentBase* GetPawnCombatComponent() const override;
	//~ End IPwanCombatInterface Interface

protected:
	//~ Begin APawn Interface.
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	URPGAbilitySystemComponent* RPGAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	URPGAttributeSet* RPGAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<UDataAsset_StartUpDataBase>CharacterStartUpData;
public:
	FORCEINLINE URPGAbilitySystemComponent* GetWarriorAbilitySystemComponent() const { return RPGAbilitySystemComponent; }

	FORCEINLINE URPGAttributeSet* GetWarriorAttributeSet() const { return RPGAttributeSet; }

};