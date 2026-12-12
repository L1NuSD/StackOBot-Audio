// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify_BotFS.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "FootstepSoundBank.h"
#include "DrawDebugHelpers.h"



void UAnimNotify_BotFS::Notify(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference
) {

	Super::Notify(MeshComp, Animation, EventReference);

	// Check Valid MeshComp and World
	// Play Default Footstep Sound in Animation Editor Preview
	if (!MeshComp || !SoundBank) {
		return;
	}

	UWorld* World = MeshComp->GetWorld();
	if (!World) {
		return;
	}

	if (World->WorldType == EWorldType::EditorPreview) {
		UGameplayStatics::PlaySound2D(World, SoundBank->DefaultSound);
		return;
	}

	// LineTrace for Ground Material
	ACharacter* Character = Cast<ACharacter>(MeshComp->GetOwner());
	if (!Character) {
		return;
	}

	const FVector Start = MeshComp->GetSocketLocation(FootBone) + FVector(0.f, 0.f, 20.f);
	const FVector End = Start - FVector(0.f, 0.f, 50.f);

	FCollisionQueryParams Params(
		SCENE_QUERY_STAT(BotFootStep), false, Character
	); // Collision Params Setting
	Params.bReturnPhysicalMaterial = true;

	// Shoot Line
	FHitResult Hit;
	const bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
	DrawDebugLine(World, Start, End, bHit ? FColor::Green : FColor::Red, false, 1.f);

	if (!bHit) {
		return;
	}

	const EPhysicalSurface Surface = UPhysicalMaterial::DetermineSurfaceType(Hit.PhysMaterial.Get());

	//Play Sound
	USoundBase* FootstepSound = SoundBank->GetSound(Surface);
	UGameplayStatics::PlaySoundAtLocation(MeshComp, FootstepSound, Hit.ImpactPoint);

	// Console Debug
	UE_LOG(LogTemp, Warning, TEXT("%s on %s (Surface%d) -> %s"), *FootBone.ToString(), *GetNameSafe(Hit.PhysMaterial.Get()), (int32)Surface, *GetNameSafe(FootstepSound));
}

