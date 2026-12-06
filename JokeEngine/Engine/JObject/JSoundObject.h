#pragma once
#include "JObject.h"

class JSoundResource;
class JContent;
class JSound;


class JSoundObject : public JObject {
public:
	JSoundObject(std::vector<XMFLOAT4X4>& vWorld, std::vector<XMFLOAT4X4>& vWorldTP, UINT uid, const char* name = nullptr);

	virtual void Reset();	// 전체 멈춤, + 초기 상태
	virtual void LoadObjectFromFile(nlohmann::json& object);


	// 재생, begin을 하면 MultiSource 하나 시작, 정지했을땐 이어서 그냥 재생, begin 한게 없으면 재생 안함
	void Play(bool begin = false, bool loop = false);
	// 정지, Pause임, 다 멈춤, AllStop은 큐에서 다 빼버림, 재생중인거 전부 제거 (false -> pause, true -> Stop)
	void Stop(bool AllStop = false);
	// 볼륨 조절
	void SetVolume(float vol);
	// submix 그룹 선택 지정 안하거나 없는것 선택 시 master로 들어간다.
	void SetSubmixGroup(std::string& submix);
	// 동시 재생 가능 개수 선택(1~kNumPlaySound)
	void SetMultiSource(UINT num);


	void SetSound(JContent* sound);
#if DEV_MODE
public:
	virtual void SaveObjectToFile(nlohmann::json& json, std::unordered_map<UINT, UINT>& IDtable);
	virtual bool RenderInspector(UINT currentFrameIndex = 0);
#endif
protected:
	UINT							m_NumSourceVoice{ 1 };

	JSound* m_Sound{};
	std::unique_ptr<JSoundResource> m_SoundResource{};

	float m_volume{ 1.f };
};