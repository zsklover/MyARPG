// Fill out your copyright notice in the Description page of Project Settings.


/*
#include "Weapons/RPGWeaponBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"

// Sets default values
ARPGWeaponBase::ARPGWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;

    // 空的根 Scene Component（不要把 Mesh 设为 Root）
    WeaponRoot = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponRoot"));
    SetRootComponent(WeaponRoot);

    // Mesh 挂在 Root 下
    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    WeaponMesh->SetupAttachment(WeaponRoot);

    // 默认不参与物理和碰撞（避免推开角色 or 干扰相机）
    WeaponMesh->SetSimulatePhysics(false);
    // WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore); //不能关闭这个
    WeaponMesh->SetRelativeLocation(FVector::ZeroVector);
    WeaponMesh->SetHiddenInGame(false);
    WeaponMesh->SetVisibility(true);
    WeaponMesh->SetCanEverAffectNavigation(false);

    // collision box（默认关闭，只有在攻击时启用）
    WeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
    WeaponCollisionBox->SetupAttachment(WeaponRoot); // 相对 mesh 挂载更直观
    WeaponCollisionBox->SetBoxExtent(FVector(20.f));
    WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeaponCollisionBox->SetGenerateOverlapEvents(false);
    WeaponCollisionBox->SetCanEverAffectNavigation(false);
    WeaponCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ARPGWeaponBase::OnCollisionBoxBeginOverlap);
    WeaponCollisionBox->OnComponentEndOverlap.AddUniqueDynamic(this, &ARPGWeaponBase::OnCollisionBoxEndOverlap);
}

void ARPGWeaponBase::OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    APawn*WeaponOwningPawn = GetInstigator<APawn>();

    checkf(WeaponOwningPawn, TEXT("Weapon %s has no valid owning pawn!"), *GetName());

    if (APawn* HitPawn = Cast<APawn>(OtherActor))
    {
        if (WeaponOwningPawn != HitPawn)
        {
            OnWeaponHitTarget.ExecuteIfBound(OtherActor);
        }
    }
}

void ARPGWeaponBase::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    APawn* WeaponOwningPawn = GetInstigator<APawn>();

    checkf(WeaponOwningPawn, TEXT("Weapon %s has no valid owning pawn!"), *GetName());

    if (APawn* HitPawn = Cast<APawn>(OtherActor))
    {
        if (WeaponOwningPawn != HitPawn)
        {
            OnWeaponPulledFromTarget.ExecuteIfBound(OtherActor);
        }
    }
}*/
#include "Weapons/RPGWeaponBase.h"
#include "Components/BoxComponent.h"
#include "RPGFunctionLibrary.h"

#include "RPGDebugHelper.h"

ARPGWeaponBase::ARPGWeaponBase()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;

    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    SetRootComponent(WeaponMesh);

    WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore); //不能关闭这个

    WeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
    WeaponCollisionBox->SetupAttachment(GetRootComponent());
    WeaponCollisionBox->SetBoxExtent(FVector(20.f));
    WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeaponCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::OnCollisionBoxBeginOverlap);
    WeaponCollisionBox->OnComponentEndOverlap.AddUniqueDynamic(this, &ThisClass::OnCollisionBoxEndOverlap);
}

void ARPGWeaponBase::OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    APawn* WeaponOwningPawn = GetInstigator<APawn>();

    checkf(WeaponOwningPawn, TEXT("Forgot to assign an instiagtor as the owning pawn for the weapon: %s"), *GetName());

    if (APawn* HitPawn = Cast<APawn>(OtherActor))
    {
        
        
            OnWeaponHitTarget.ExecuteIfBound(OtherActor);
        
    }
}

void ARPGWeaponBase::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    APawn* WeaponOwningPawn = GetInstigator<APawn>();

    checkf(WeaponOwningPawn, TEXT("Forgot to assign an instiagtor as the owning pawn for the weapon: %s"), *GetName());

    if (APawn* HitPawn = Cast<APawn>(OtherActor))
    {
        
        
            OnWeaponHitTarget.ExecuteIfBound(OtherActor);
        
    }
}


