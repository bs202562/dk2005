#pragma once

#include "imgui.h"
#include "ImwWindowManagerDX11.h"
#include "DKSprite.h"
#include <vector>

using namespace ImWindow;

class SpkFileEditor : public ImwWindow
{
public:
	SpkFileEditor(const char* spkPath);
	~SpkFileEditor();

	virtual void OnGui();

protected:
	
private:
	std::vector<DKSprite*> m_Sprites;
};