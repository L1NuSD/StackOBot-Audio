#pragma once

#include "CoreMinimal.h"
#include "Chaos/ChaosEngineInterface.h"
#include "Engine/DataAsset.h"
#include "FootstepSoundBank.generated.h"

class USoundBase;
class USoundAttenuation;
class USoundSubmixBase;

USTRUCT()
struct FSurfaceSoundSet
{
	GENERATED_BODY()

	/** One of these is picked at random for every step. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TArray<TObjectPtr<USoundBase>> Sounds;

	/** Each step plays at a random volume between Min and Max. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio", meta=(ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	FFloatInterval VolumeRange = FFloatInterval(0.9f, 1.f);

	/** Each step plays at a random pitch between Min and Max (1 = original pitch). */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio", meta = (ClampMin = "0.5", ClampMax = "1.5", UIMin = "0.5", UIMax = "1.5"))
	FFloatInterval PitchRange = FFloatInterval(0.95f, 1.05f);

	/** Never play the same sound twice in a row. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	bool bAvoidRepeat = true;
	mutable int32 LastIndex = INDEX_NONE;


};

struct FSurfaceSoundPick
{
	USoundBase* Sound = nullptr;
	float Volume = 1.f;
	float Pitch = 1.f;
};


UCLASS()
class STACKOBOT_API UFootstepSoundBank : public
UDataAsset
{
	GENERATED_BODY()

public:
	FSurfaceSoundPick GetSound(EPhysicalSurface Surface) const;

	/** Surfaces that are not in Surface Sounds (or have no sounds) use this surface's sounds instead. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TEnumAsByte<EPhysicalSurface> DefaultSurface = SurfaceType1;

	/** Footstep sounds for each surface type. Click + to add a surface; surfaces not listed use Default Surface.*/
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TMap<TEnumAsByte<EPhysicalSurface>, FSurfaceSoundSet> SurfaceSounds;

	/** Distance falloff and spatialization for all footsteps in this bank. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundAttenuation> Attenuation = nullptr;

	/** Reverb Submix that the footstep sent to . */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio")
	TObjectPtr<USoundSubmixBase> ReverbSubmix = nullptr;

	/** Reverb Submix Send Level. */
	UPROPERTY(EditAnywhere, Category = "Footstep Audio", meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
	float ReverbSendLevel = 0.2f;

	

#if WITH_EDITORONLY_DATA
	/** Surface to audition if Audition is clicked. */
	UPROPERTY(EditAnywhere, Category = "Audition")
	TEnumAsByte<EPhysicalSurface> AuditionSurface = SurfaceType1;
#endif

#if WITH_EDITOR
	/** Play footstep from Audition Surface. */
	UFUNCTION(CallInEditor, Category = "Audition")
	void Audition();
#endif
};