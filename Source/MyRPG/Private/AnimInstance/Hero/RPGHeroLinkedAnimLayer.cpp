// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/Hero/RPGHeroLinkedAnimLayer.h"
#include "AnimInstance/Hero/RPGHeroAnimInstance.h"

URPGHeroAnimInstance* URPGHeroLinkedAnimLayer::GetHeroAnimInstance() const
{
    return Cast<URPGHeroAnimInstance>(GetOwningComponent()->GetAnimInstance());
}
