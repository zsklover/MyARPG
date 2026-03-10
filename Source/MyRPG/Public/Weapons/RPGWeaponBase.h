// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RPGWeaponBase.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USceneComponent;

DECLARE_DELEGATE_OneParam(FOnWeaponHitTargetDelegate, AActor*)

DECLARE_DELEGATE_OneParam(FOnTargetInteractedDelegate, AActor*)

UCLASS()
class MYRPG_API ARPGWeaponBase : public AActor
{
    GENERATED_BODY()

public:
    ARPGWeaponBase();

    FOnWeaponHitTargetDelegate OnWeaponHitTarget;
    FOnWeaponHitTargetDelegate OnWeaponPulledFromTarget;

    // 根节点（空 Scene component）
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    USceneComponent* WeaponRoot;

    // 让其他类能访问 mesh（或提供 getter）
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    UStaticMeshComponent* WeaponMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    UBoxComponent* WeaponCollisionBox;

protected:
    UFUNCTION()
    virtual void OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    virtual void OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:
    FORCEINLINE UBoxComponent* GetWeaponCollisionBox() const { return WeaponCollisionBox; }
    FORCEINLINE UStaticMeshComponent* GetWeaponMesh() const { return WeaponMesh; }
};

/*#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RPGWeaponBase.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USceneComponent;

DECLARE_DELEGATE_OneParam(FOnTargetInteractedDelegate, AActor*)

UCLASS()
class MYRPG_API ARPGWeaponBase : public AActor
{
    GENERATED_BODY()
    
public:    
    ARPGWeaponBase();

    FOnTargetInteractedDelegate OnWeaponHitTarget;
    FOnTargetInteractedDelegate OnWeaponPulledFromTarget;

    // 根节点（空 Scene component）
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    USceneComponent* WeaponRoot;

    // 让其他类能访问 mesh（或提供 getter）
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    UStaticMeshComponent* WeaponMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
    UBoxComponent* WeaponCollisionBox;

protected:
    UFUNCTION()
    virtual void OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    virtual void OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:
    FORCEINLINE UBoxComponent* GetWeaponCollisionBox() const { return WeaponCollisionBox; }
    FORCEINLINE UStaticMeshComponent* GetWeaponMesh() const { return WeaponMesh; }
};
*/
