// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_BotFS.generated.h"

class UFootstepSoundBank;

UCLASS()
class STACKOBOT_API UAnimNotify_BotFS : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

	// SoundBank
	UPROPERTY(EditAnywhere, Category = "Footstep SoundBank")
	TObjectPtr<UFootstepSoundBank> SoundBank;

	//Foot Skeletal
	UPROPERTY(EditAnywhere, Category = "Foot")
	FName FootBone = TEXT("foot_l");
	
};
