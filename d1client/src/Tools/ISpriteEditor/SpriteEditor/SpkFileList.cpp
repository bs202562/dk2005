#include "SpkFileList.h"
#include "FileUtils.h"
#include "SpkFileEditor.h"

static bool stringEndWith(const std::string str, const std::string needle)
{
	if (str.length() >= needle.length())
	{
		return (0 == str.compare(str.length() - needle.length(), needle.length(), needle));
	}
	return false;
}

SpkFileList::SpkFileList(const char* pTitle)
{
	SetTitle(pTitle);
	SetAlone(true);

	pFirstWindow = NULL;
	m_selectedIdx = -1;
	findSpkFileList();
}

SpkFileList::~SpkFileList()
{
	
}

void SpkFileList::OnGui()
{
	auto iter = m_spkFileList.begin();
	int tmpi = 0;
	for (; iter != m_spkFileList.end(); iter++)
	{
		if (ImGui::Selectable(iter->name.c_str(), m_selectedIdx == tmpi))
		{
			m_selectedIdx = tmpi;

			// open file editor
			ImWindow::ImwWindowManager& oMgr = *ImWindow::ImwWindowManager::GetInstance();

			if (pFirstWindow == NULL)
			{
				pFirstWindow = new SpkFileEditor(iter->path.c_str());
				oMgr.Dock(pFirstWindow, E_DOCK_ORIENTATION_RIGHT, 0.79);
			}else{
				ImwWindow* pWindow = new SpkFileEditor(iter->path.c_str());
				oMgr.DockWith(pWindow, pFirstWindow, E_DOCK_ORIENTATION_CENTER);
			}
		}

		tmpi++;
	}
}

void SpkFileList::findSpkFileList()
{
	std::string relPath = "data/image";
	std::vector<std::string> fileLists = FileUtils::getInstance()->listFiles(relPath);

	auto iter = fileLists.begin();
	for (; iter != fileLists.end(); iter ++)
	{
		// endWith .spki
		if (stringEndWith(*iter, ".spk")) {
			std::string::size_type pos;
			std::string tmpStr = *iter;
			pos = tmpStr.find(relPath);

			if (pos != std::string::npos){

				tmpStr = tmpStr.substr(pos, tmpStr.length());
			}

			struct FileEntry entry;
			entry.name = tmpStr;
			entry.path = *iter;
			m_spkFileList.push_back(entry);
		}
	}
}
