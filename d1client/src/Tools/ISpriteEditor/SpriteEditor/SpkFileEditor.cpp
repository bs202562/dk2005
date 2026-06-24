#include "SpkFileEditor.h"
#include "SpkManager.h"

SpkFileEditor::SpkFileEditor(const char* spkPath)
{
	SetTitle("SpkFileEditor");


	CSpritePack* tmpSpk = SpkManager::getInstance()->loadSPK(spkPath);
	int spkSize = tmpSpk->GetSize();

	for (int i = 0; i < spkSize; i ++)
	{
		DKSprite *tmpSprite = new DKSprite;
		tmpSprite->initFromSPK(spkPath, i);

		m_Sprites.push_back(tmpSprite);
	}
}

SpkFileEditor::~SpkFileEditor()
{

}

void SpkFileEditor::OnGui()
{
	static bool h_borders = true;
	static bool v_borders = true;
	static int columns_count = m_Sprites.size();


	for (int i = 0; i < columns_count; i++)
	{
		if (ImGui::GetColumnIndex() == 0)
			ImGui::Separator();

		if (i < m_Sprites.size()) {
			DKSprite *m_tmpSprite = m_Sprites[i];

			float width = m_tmpSprite->getWidth();
			float height = m_tmpSprite->getHeight();

			ImGui::Text("index:%i, Width %.2f, x Height %.2f", i, width, height);

			ImGui::Image(m_tmpSprite->getTextureID(), ImVec2(width, height));

			ImGui::NextColumn();
		}
	}
}