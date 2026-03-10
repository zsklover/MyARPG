// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/RPGBaseAnimInstance.h"
#include "RPGHeroLinkedAnimLayer.generated.h"

class URPGHeroAnimInstance;
/**
 * 
 */
UCLASS()
class MYRPG_API URPGHeroLinkedAnimLayer : public URPGBaseAnimInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, meta = (BlueprintThreadSafe))
	URPGHeroAnimInstance* GetHeroAnimInstance() const;
};
