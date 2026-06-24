#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include "imgui.h"
#include "SpkFileList.h"
#include "SpkFileEditor.h"

#ifndef CONSOLE
#include <Windows.h>
#endif

using namespace ImWindow;

class MyMenu : public ImwMenu
{
public:
	MyMenu()
		: ImwMenu(-1)
	{
	}

	virtual void OnMenu()
	{
		if (ImGui::BeginMenu("My menu"))
		{
			if (ImGui::MenuItem("Exit"))
			{
				ImWindow::ImwWindowManager::GetInstance()->Destroy();
			}

			ImGui::EndMenu();
		}
	}
};

void PreInitSample()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
}

void InitSample()
{
	ImWindow::ImwWindowManager& oMgr = *ImWindow::ImwWindowManager::GetInstance();
	ImGuiStyle& style = ImGui::GetStyle();

	style.Colors[ImGuiCol_WindowBg] = ImVec4(0.095f, 0.095f, 0.095f, 1.f);
	style.Colors[ImGuiCol_ChildWindowBg] = ImVec4(0.204f, 0.204f, 0.204f, 1.f);
	style.Colors[ImGuiCol_MenuBarBg] = style.Colors[ImGuiCol_WindowBg];

	oMgr.SetMainTitle("IspkEditor");

	new MyMenu();
	// new MyStatusBar();

	ImwWindow* spkFileList = new SpkFileList();
	oMgr.Dock(spkFileList);
	
	/*
	ImwWindow* pWindow2 = new SpkFileEditor();
	oMgr.Dock(pWindow2, E_DOCK_ORIENTATION_RIGHT, 0.79);

	ImwWindow* pWindow3 = new SpkFileEditor();
	oMgr.DockWith(pWindow3, pWindow2, E_DOCK_ORIENTATION_CENTER);

	ImwWindow* pWindow4 = new SpkFileEditor();
	oMgr.DockWith(pWindow4, pWindow2, E_DOCK_ORIENTATION_CENTER);
	*/
}