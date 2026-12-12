#include "FootstepSoundBank.h"
#include "Sound/SoundBase.h"


USoundBase* UFootstepSoundBank::GetSound(EPhysicalSurface Surface) const
{

	const TObjectPtr<USoundBase>* Found = SurfaceSounds.Find(Surface);

	if(Found && *Found)
	{
		return *Found;
	}

	return DefaultSound;

}