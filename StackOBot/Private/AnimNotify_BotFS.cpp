// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify_BotFS.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameFramework/Character.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "FootstepSoundBank.h"
#include "DrawDebugHelpers.h"
#include "Sound/SoundAttenuation.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundSubmix.h"
#include "BotAudioLog.h"
#include "HAL/IConsoleManager.h"
#include "EngineUtils.h"
#include "Sound/AudioVolume.h"



static TAutoConsoleVariable<int32> CVarBotAudioDebug(
	TEXT("bot.Audio.Debug"),
	0,
	TEXT("Footstep audio debug. 0: off, 1: log, 2: log + trace lines"),
	ECVF_Cheat);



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

	if (World->WorldType == EWorldType::EditorPreview)
	{
		const auto SoundData = SoundBank->GetSound(PreviewSurface);
		if (SoundData.Sound)
		{

			UGameplayStatics::PlaySound2D(World, SoundData.Sound,SoundData.Volume, SoundData.Pitch);
		}
		
		return;
	}

	// LineTrace for Ground Material
	ACharacter* Character = Cast<ACharacter>(MeshComp->GetOwner());
	if (!Character)
	{
		return;
	}

	const FVector Start = MeshComp->GetSocketLocation(FootBone) + FVector(0.f, 0.f, 20.f);
	const FVector End = Start - FVector(0.f, 0.f, 50.f);

	FCollisionQueryParams Params(
		SCENE_QUERY_STAT(BotFootStep), false, Character
	); // Collision Params Setting
	Params.bReturnPhysicalMaterial = true;

	// Shoot Line
	const int32 DebugLevel = CVarBotAudioDebug.GetValueOnGameThread();
	FHitResult Hit;
	const bool bHit = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
	if (DebugLevel >= 2) 
	{
		DrawDebugLine(World, Start, End, bHit ? FColor::Green : FColor::Red, false, 1.f);

	}
	
	if (!bHit) {
		return;
	}

	const EPhysicalSurface Surface = UPhysicalMaterial::DetermineSurfaceType(Hit.PhysMaterial.Get());

	// Check if in AudioVolume
	bool bInAudioVolume = false;
	for (TActorIterator<AAudioVolume> It(World); It; ++It) 
	{
		if (It->GetEnabled() && It->EncompassesPoint(Hit.ImpactPoint))
		{
			bInAudioVolume = true;
			break;
		}
	}

	// Spawn Sound at Location
	// Send to Revevrb Submix according to Reverb Send Level
	FSurfaceSoundPick FootstepSound = SoundBank->GetSound(Surface);
	UAudioComponent* AudioComp = UGameplayStatics::SpawnSoundAtLocation(MeshComp, FootstepSound.Sound, Hit.ImpactPoint, FRotator::ZeroRotator,FootstepSound.Volume, FootstepSound.Pitch, 0.f, SoundBank->Attenuation);
	if (AudioComp && SoundBank->ReverbSubmix && !bInAudioVolume)
	{
		AudioComp->SetSubmixSend(SoundBank->ReverbSubmix, SoundBank->ReverbSendLevel);
	}

	// Console Debug
	if (DebugLevel >= 1)
	{
		// Surface display name from Project Settings
		const FString SurfaceName = StaticEnum<EPhysicalSurface>()->GetDisplayNameTextByValue(Surface).ToString();

		// Message for log and screen
		const FString Msg = FString::Printf(TEXT("%s | %s (%s) | %s | vol %.2f | pitch %.2f | %s"),
			*FootBone.ToString(), *GetNameSafe(Hit.PhysMaterial.Get()), *SurfaceName,
			*GetNameSafe(FootstepSound.Sound), FootstepSound.Volume, FootstepSound.Pitch, bInAudioVolume ? TEXT("Indoor") : TEXT("Outdoor"));

		UE_LOG(LogBotAudio, Log, TEXT("%s"), *Msg);

		if (GEngine)
		{
			const bool bLeftFoot = (FootBone == FName(TEXT("foot_l")));
			const FColor Color = bLeftFoot ? FColor::Cyan : FColor::Yellow;
			const int32 Key = bLeftFoot ? 1 : 2;   
			GEngine->AddOnScreenDebugMessage(Key, 2.f, Color, Msg);
		}
	}
	
}

