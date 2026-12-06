#include "JSound.h"
#include "JContentManager.h"
#include "Engine/JSoundEngine/SoundFileImporter.h"



bool JSound::LoadFromFile()
{
	auto ext = m_FullFilePath.extension();
	if (".wav" == ext || ".WAV" == ext) {
		if (not WavTool::Import(m_FullFilePath, m_RawAudioDataSize, m_RawAudioData, m_WaveFormat))
			return false;
	}
	return true;
}


#if DEV_MODE
void JSound::RenderGUI(ImVec2 startPos, void* imageref)
{
	auto& content = JGlobalContentManager::GetInstance()->GetManager()->GetContentTable();
	void* imagep = content.contains("Resource/JKEngine/Textures/SoundFile.dds") ? content["Resource/JKEngine/Textures/SoundFile.dds"]->GetDedicatedFactor() : nullptr;
	JContent::RenderGUI(startPos, imagep);
}
#endif