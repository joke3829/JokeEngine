#include "JSoundResourceXAudio2.h"
#include "Engine/JContent/JSound.h"
#include "JSoundEngine.h"

SourceVoicePtr::SourceVoicePtr(JSound* sound, void* callback)
{
	if (sound) {
		auto p =JSoundEngine::GetInstance()->GetXAudio2();
		ThrowIfFailed(p->CreateSourceVoice(&m_Voice, sound->GetWaveFormatEX(), 0, 2.f, reinterpret_cast<IXAudio2VoiceCallback*>(callback)));
	}
}

SourceVoicePtr::~SourceVoicePtr()
{
	if (m_Voice) m_Voice->DestroyVoice();
}

void SourceVoicePtr::ReMakeVoice(JSound* sound, void* callback)
{
	if (sound) {
		if (m_Voice) m_Voice->DestroyVoice();
		auto p = JSoundEngine::GetInstance()->GetXAudio2();
		ThrowIfFailed(p->CreateSourceVoice(&m_Voice, sound->GetWaveFormatEX(), 0, 2.f, reinterpret_cast<IXAudio2VoiceCallback*>(callback)));
	}
}


bool JXAudio2SoundCallback::GetPlayState()
{
	bool ret = m_PlayStates.load(std::memory_order_acquire);
	return ret;
}

void JXAudio2SoundCallback::OnBufferStart(void* pBufferContext)
{
	m_PlayStates.store(true, std::memory_order_release);
}

void JXAudio2SoundCallback::OnBufferEnd(void* pBufferContext)
{
	m_PlayStates.store(false, std::memory_order_release);
}


JSoundResourceXAudio2::JSoundResourceXAudio2()
{
	m_SourceVoices.reserve(kNumPlaySound);
	m_Callbacks.reserve(kNumPlaySound);
	// 1개는 준비해놓기
	m_Callbacks.emplace_back(std::move(std::make_unique<JXAudio2SoundCallback>()));
	m_Callbacks[0]->Initialize();
	m_SourceVoices.emplace_back(m_Sound, m_Callbacks[0].get());
}

void JSoundResourceXAudio2::SetSound(JContent* sound)
{
	if (auto p = dynamic_cast<JSound*>(sound)) {
		m_Sound = p;
		for (UINT i = 0; i < m_SourceVoices.size(); ++i) {
			m_Callbacks[i]->Initialize();
			m_SourceVoices[i].ReMakeVoice(m_Sound, m_Callbacks[i].get());
		}
	}
}

void JSoundResourceXAudio2::SetVolume(float vol)
{
	for (UINT i = 0; i < m_SourceVoices.size(); ++i)
		m_SourceVoices[i].m_Voice->SetVolume(vol);
}

void JSoundResourceXAudio2::Play(bool begin, bool loop)
{
	if (m_Sound) {
		if (begin) {
			// 비어있는거 찾고 없으면 마지막 재생했던거 제거 후 재재생
			int index = FindEmptyVoice();
			if (index == -1) index = m_LatePlayIndex;
			m_SourceVoices[index].m_Voice->Stop();
			m_SourceVoices[index].m_Voice->FlushSourceBuffers();
			XAUDIO2_BUFFER buffer{};
			buffer.pAudioData = m_Sound->GetRawAudioData();
			buffer.AudioBytes = m_Sound->GetRawAudioDataSize();
			buffer.LoopCount = loop ? XAUDIO2_LOOP_INFINITE : 0;
			m_SourceVoices[index].m_Voice->SubmitSourceBuffer(&buffer);
			m_SourceVoices[index].m_Voice->Start();

			m_LatePlayIndex = index;
		}
		else {
			for (int i = 0; i < m_SourceVoices.size(); ++i) {
				if (m_Callbacks[i]->GetPlayState()) {
					m_SourceVoices[i].m_Voice->Start();
				}
			}
		}
	}
}


void JSoundResourceXAudio2::Stop(bool AllStop)
{
	if (AllStop) {
		for (UINT i = 0; i < m_SourceVoices.size(); ++i) {
			m_SourceVoices[i].m_Voice->Stop();
			m_SourceVoices[i].m_Voice->FlushSourceBuffers();
		}
	}
	else
		for (UINT i = 0; i < m_SourceVoices.size(); ++i)
			m_SourceVoices[i].m_Voice->Stop();
}

void JSoundResourceXAudio2::SetSubMixGroup(std::string& submixname)
{
	
}

void JSoundResourceXAudio2::SetMultiSource(UINT num)
{
	size_t s = m_SourceVoices.size();
	if (s == num) return;

	if (num > kNumPlaySound) num = kNumPlaySound;
	m_SourceVoices.resize(num);
	m_Callbacks.resize(num);
	for (int i = s; i < m_SourceVoices.size(); ++i) {
		m_Callbacks[i].reset();
		m_Callbacks[i] = std::make_unique<JXAudio2SoundCallback>();
		m_Callbacks[i]->Initialize();
		m_SourceVoices[i].ReMakeVoice(m_Sound, m_Callbacks[i].get());
	}
}

int JSoundResourceXAudio2::FindEmptyVoice()
{
	for (int i = 0; i < m_SourceVoices.size();++i) {
		if (not m_Callbacks[i]->GetPlayState())
			return i;
	}

	return -1;
}

