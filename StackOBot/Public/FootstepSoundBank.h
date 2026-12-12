#pragma once

#include "CoreMinimal.h"
#include "Chaos/ChaosEngineInterface.h"
#include "Engine/DataAsset.h"
#include "FootstepSoundBank.generated.h"

class USoundBase;

UCLASS()
class STACKOBOT_API UFootstepSoundBank : public
UDataAsset
{
	GENERATED_BODY()

public:
	USoundBase* GetSound(EPhysicalSurface Surface) const;

	UPROPERTY(EditAnywhere, Category = "Footstep Audio", meta = (DisplayName = "Default Sound"))
	TObjectPtr<USoundBase> DefaultSound;

	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundBase> StoneSound;

	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundBase> GravelSound;

	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundBase> MetalSound;

	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundBase> GrassSound;

};