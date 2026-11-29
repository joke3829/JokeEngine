#pragma once
#include "stdafx.h"

class JContent;

class JSoundResource {
public:
	virtual void SetSound(JContent* sound) {}
	virtual void SetVolume(float vol) {}
	virtual void Play(bool begin = false, bool loop = false) {}
	virtual void Stop(bool AllStop = false) {}

	virtual void SetSubMixGroup(std::string& submixname) {}
	virtual void SetMultiSource(UINT num) {}
};