// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/RPGHeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Components/Input/RPGInputComponent.h"
#include "Tags/RPGPlayTags.h"
#include "AbilitySystem/RPGAbilitySystemComponent.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "Weapons/RPGWeaponBase.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "Components/Combat/HeroCombatComponent.h"
#include "GameplayTagContainer.h"

#include "GameFramework/CharacterMovementComponent.h"



ARPGHeroCharacter::ARPGHeroCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 200.f;
	CameraBoom->SocketOffset = FVector(0.f, 55.f, 65.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	HeroCombatComponent = CreateDefaultSubobject<UHeroCombatComponent>(TEXT("HeroCombatComponent"));
}

UPawnCombatComponentBase* ARPGHeroCharacter::GetPawnCombatComponent() const
{
	return HeroCombatComponent;
}

void ARPGHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(RPGAbilitySystemComponent);

			if (!LoadedData->StarterWeaponClass.IsNull())
			{
				DefaultWeaponClass = LoadedData->StarterWeaponClass;
			}
		}
	}
}

void ARPGHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	checkf(InputConfigDataAsset, TEXT("Forgot to assign a valid data asset as input config"));

	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);

	URPGInputComponent* RPGInputComponent = CastChecked<URPGInputComponent>(PlayerInputComponent);

	RPGInputComponent->BindNativeInputAction(InputConfigDataAsset, RPGGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ARPGHeroCharacter::Input_Move);
	RPGInputComponent->BindNativeInputAction(InputConfigDataAsset, RPGGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ARPGHeroCharacter::Input_Look);
	RPGInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityInputPressed, &ThisClass::Input_AbilityInputPressed);

	//RPGInputComponent->BindNativeInputAction(InputConfigDataAsset, RPGGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move);
	//RPGInputComponent->BindNativeInputAction(InputConfigDataAsset, RPGGameplayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ThisClass::Input_Look);


}

void ARPGHeroCharacter::BeginPlay()
{
	Super::BeginPlay();
	/*
	// 这里写逻辑
	// Spawn 并附加武器（如果 DefaultWeaponClass 被设置过）
	if (!DefaultWeaponClass.IsNull())
	{
		UClass* WeaponBPClass = DefaultWeaponClass.LoadSynchronous();
		if (WeaponBPClass && GetWorld())
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();

			// 在角色位置生成武器 actor
			FVector SpawnLocation = GetActorLocation();
			FRotator SpawnRotation = GetActorRotation();

			EquippedWeapon = GetWorld()->SpawnActor<ARPGWeaponBase>(WeaponBPClass, SpawnLocation, SpawnRotation, SpawnParams);
			// Spawn 后的处理（替换你现有的 spawn-attch 片段）
			if (EquippedWeapon)
			{
				const FName SocketName(TEXT("AxeRightHandSocket"));

				// 检查 socket 是否存在，便于定位问题
				if (!GetMesh()->DoesSocketExist(SocketName))
				{
					UE_LOG(LogTemp, Warning, TEXT("AxeRightHandSocket does not exist on mesh!"));
				}

				// 附加到骨骼（使用 SnapToTargetNotIncludingScale 更常用）
				EquippedWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);

				// 不要启用整个 Actor 的碰撞（碰撞用 WeaponCollisionBox 控制）
				EquippedWeapon->SetActorEnableCollision(false);

				// 再次确保 Mesh 本身不会参与摄像机碰撞或物理
				if (EquippedWeapon->GetWeaponMesh())
				{
					EquippedWeapon->GetWeaponMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
					EquippedWeapon->GetWeaponMesh()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
					EquippedWeapon->GetWeaponMesh()->SetHiddenInGame(false);
					EquippedWeapon->GetWeaponMesh()->SetVisibility(true);

					// 打印一下包围盒大小，检查是否异常大导致 SpringArm 被推远
					const FBoxSphereBounds Bounds = EquippedWeapon->GetWeaponMesh()->Bounds;
					UE_LOG(LogTemp, Log, TEXT("Weapon spawned: %s, Mesh Bounds Extent: %s"), *GetNameSafe(EquippedWeapon), *Bounds.BoxExtent.ToString());
				}

				UE_LOG(LogTemp, Log, TEXT("Spawned and attached weapon: %s"), *GetNameSafe(EquippedWeapon));
			}

		}
	}*/
}

void ARPGHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);

		AddMovementInput(ForwardDirection, MovementVector.Y);
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection, MovementVector.X);
	}

}

void ARPGHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}

	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}

}

void ARPGHeroCharacter::Input_SwitchTargetTriggered(const FInputActionValue& InputActionValue)
{
}

void ARPGHeroCharacter::Input_SwitchTargetCompleted(const FInputActionValue& InputActionValue)
{
}

void ARPGHeroCharacter::Input_PickUpStonesStarted(const FInputActionValue& InputActionValue)
{
}

void ARPGHeroCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	RPGAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void ARPGHeroCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	RPGAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}
