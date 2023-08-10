#pragma once

#include <GameDev2D.h>
#include "Constants.h"

namespace GameDev2D 
{

    class AssetLoading
    {
    public:
        AssetLoading();
        ~AssetLoading();

		//0 = Level Up, 1 = Music, 2 = Strike, 3 = Victory
		void PlayAudioClip(int sound);
		void StopAudioClip(int sound);

    private:
        Audio * m_AudioClips[AUDIO_ASSETS];

		string m_Filenames[ART_ASSETS];
		string m_AudioNames[AUDIO_ASSETS];
	};

};