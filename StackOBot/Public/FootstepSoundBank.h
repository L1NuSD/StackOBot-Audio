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
	/** Played when the surface has no physical material, or its surface type has no sound in Surface Sounds.*/
	UPROPERTY(EditAnywhere, Category = "Footstep Audio", meta = (DisplayName = "Default Sound"))
	TObjectPtr<USoundBase> DefaultSound;
	
	/** Footstep sound for each surface type. Click + to add a surface; surfaces not listed use Default Sound.*/
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TMap<TEnumAsByte<EPhysicalSurface>, TObjectPtr<USoundBase>> SurfaceSounds;

};