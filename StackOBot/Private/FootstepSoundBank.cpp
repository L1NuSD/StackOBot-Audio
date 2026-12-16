#include "FootstepSoundBank.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"


FSurfaceSoundPick UFootstepSoundBank::GetSound(EPhysicalSurface Surface) const
{
	// Find Sound according to Surface
	const FSurfaceSoundSet* Found = SurfaceSounds.Find(Surface);
	FSurfaceSoundPick Pick;


	if (!Found || Found->Sounds.IsEmpty())
	{
		Found = SurfaceSounds.Find(DefaultSurface);
	}

	if(Found && !Found->Sounds.IsEmpty())
	{
		int32 Index = 0;
		int32 TotalSoundNum = Found->Sounds.Num();
		// Avoid Repeat last played sound
		if ( Found->bAvoidRepeat && Found->LastIndex != INDEX_NONE && Found->LastIndex < TotalSoundNum && TotalSoundNum > 1)
		{
			Index = FMath::RandRange(0, TotalSoundNum - 2);
			if (Index >= Found->LastIndex)
			{
				Index++;
			}
		}
		else
		{
			Index = FMath::RandRange(0, TotalSoundNum -1);
		}
		
		Found->LastIndex = Index;

		// Update 
		Pick.Sound = Found->Sounds[Index];
		Pick.Volume = FMath::FRandRange(Found->VolumeRange.Min, Found->VolumeRange.Max);
		Pick.Pitch = FMath::FRandRange(Found->PitchRange.Min, Found->PitchRange.Max);
	}

	return Pick;

}

#if WITH_EDITOR
void UFootstepSoundBank::Audition()
{
	FSurfaceSoundPick AuditionSoundPick = GetSound(AuditionSurface);

	if (!AuditionSoundPick.Sound)
	{
		return;
	}

	UGameplayStatics::PlaySound2D(GWorld, AuditionSoundPick.Sound, AuditionSoundPick.Volume, AuditionSoundPick.Pitch);

}

#endif