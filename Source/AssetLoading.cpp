#include "AssetLoading.h"

GameDev2D::AssetLoading::AssetLoading()
{
	for (int i = 0; i < ART_ASSETS; i++)
	{
		if (i == 0)
		{
			m_Filenames[i] = "Background";
		}

		if (i > 0 && i < 6)
		{
			m_Filenames[i] = "Level";
			m_Filenames[i].append(to_string(i));
		}

		if (i == 6)
			m_Filenames[i] = "Winner";

		if (i == 7)
			m_Filenames[i] = "Block";

		Log::Message("Loaded: " + m_Filenames[i]);
		LoadTexture(m_Filenames[i]);
	}


	for (int i = 0; i < AUDIO_ASSETS; i++)
	{
		if (i == 0)
		{
			m_AudioNames[i] = "LevelUp";
		}

		if (i == 1)
		{
			m_AudioNames[i] = "Music";
		}

		if (i == 2)
			m_AudioNames[i] = "Strike";

		if (i == 3)
			m_AudioNames[i] = "Victory";

		Log::Message("Loaded: " + m_AudioNames[i]);
		LoadAudio(m_AudioNames[i]);
		m_AudioClips[i] = new Audio(m_AudioNames[i]);

	}
	m_AudioClips[1]->SetDoesLoop(true);
	m_AudioClips[1]->Play();
}

GameDev2D::AssetLoading::~AssetLoading()
{
	for (int i = 0; i < ART_ASSETS; i++)
	{
		Log::Message("Unloaded: " + m_Filenames[i]);
		UnloadTexture(m_Filenames[i]);
	}

	for (int i = 0; i < AUDIO_ASSETS; i++)
	{
		SafeDelete(m_AudioClips[i]);
		Log::Message("Unloaded: " + m_AudioNames[i]);
		UnloadAudio(m_AudioNames[i]);
	}
}


void GameDev2D::AssetLoading::PlayAudioClip(int sound)
{
	m_AudioClips[sound]->Play();
}

void GameDev2D::AssetLoading::StopAudioClip(int sound)
{
	m_AudioClips[sound]->Stop();
}
