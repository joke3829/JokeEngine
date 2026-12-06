#pragma once
#include "JSoundResourceInterface.h"

// 볼륨 가지고 재생성 되면 볼륨 적용하기
// 

class JSound;

class SourceVoicePtr {
public:
	SourceVoicePtr() = default;
	SourceVoicePtr(JSound* sound, void* callback);
	~SourceVoicePtr();

	void ReMakeVoice(JSound* sound, void* callback);
	IXAudio2SourceVoice* m_Voice{};
};


class JXAudio2SoundCallback : public IXAudio2VoiceCallback {
public:
	// true = 재생중, false = x
	void Initialize() { m_PlayStates.store(false, std::memory_order_release); }
	bool GetPlayState();

	void OnBufferStart(void* pBufferContext);
	void OnBufferEnd(void* pBufferContext);
	void OnLoopEnd(void* pBufferContext) {}
	void OnStreamEnd() {}
	void OnVoiceError(void* pBufferContext, HRESULT Error) {}
	void OnVoiceProcessingPassEnd() {}
	void OnVoiceProcessingPassStart(UINT32 BytesRequired) {}
protected:
	std::atomic<bool> m_PlayStates{};
};

class JSoundResourceXAudio2 : public JSoundResource {
public:
	JSoundResourceXAudio2();

	virtual void SetSound(JContent* sound);
	virtual void SetVolume(float vol);
	virtual void Play(bool begin = false, bool loop = false);
	virtual void Stop(bool AllStop);

	virtual void SetSubMixGroup(std::string& submixname);
	virtual void SetMultiSource(UINT num);
protected:
	int FindEmptyVoice();

	JSound*						m_Sound{};

	std::vector<SourceVoicePtr> m_SourceVoices{};
	std::vector<std::unique_ptr<JXAudio2SoundCallback>> m_Callbacks{};

	std::string					m_SubMixGroupName{};
	UINT						m_LatePlayIndex{};
};