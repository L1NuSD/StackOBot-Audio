#include "FootstepSoundBank.h"
#include "Sound/SoundBase.h"


USoundBase* UFootstepSoundBank::GetSound(EPhysicalSurface Surface) const
{

	USoundBase* SelectedSound = nullptr;

	// Switch
	switch (Surface)
	{
	case SurfaceType1:
		SelectedSound = StoneSound;
		break;
	case SurfaceType2:
		SelectedSound = GravelSound;
		break;
	case SurfaceType3:
		SelectedSound = MetalSound;
		break;
	case SurfaceType4:
		SelectedSound = GrassSound;
		break;
	default:
		SelectedSound = DefaultSound;
		break;
	}

	if (!SelectedSound)
	{
		SelectedSound = DefaultSound;
	}

	return SelectedSound;

}