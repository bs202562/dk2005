#pragma once

#include "imgui.h"
#include "ImwWindowManagerDX11.h"

#include <vector>

using namespace ImWindow;

struct FileEntry{
	std::string name;
	std::string path;
};

class SpkFileList : public ImwWindow
{
public:
	SpkFileList(const char* pTitle = "SpkFileList");
	~SpkFileList();

	virtual void OnGui();

private:
	std::vector<FileEntry> m_spkFileList;

	void findSpkFileList();

	int m_selectedIdx;

	ImwWindow* pFirstWindow;
};
