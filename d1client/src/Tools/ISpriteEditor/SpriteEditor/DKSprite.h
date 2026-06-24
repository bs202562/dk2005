#pragma once

#include <string>
#include "imgui.h"

class ID3D11ShaderResourceView;

class DKSprite
{
public:
	static DKSprite* create();
	static DKSprite* create(std::string spkFilePath, int index, int ppkIndex = -1);

	ImTextureID getTextureID() { return (ImTextureID)m_textureView; }
	int getWidth() { return m_width; }
	int getHeight() { return m_height; }

	bool initFromSPK(std::string spkFilePath, int index);
	/*
	bool initFromSSPK(std::string sspkFilePath, int index);
	bool initFromISPK(std::string ispkFilePath, int index);
	bool initFromASPK(std::string aspkFilePath, std::string ppkFilePath, int index, int ppkIndex);
	*/
protected:
	bool initFromRGB565RawData(unsigned short *tmpData, int width, int height);

private:
	ID3D11ShaderResourceView* m_textureView;

	int m_width;
	int m_height;
};

std::string getFilePathNoExt(std::string path);
std::string getFilePathExt(std::string path);
std::string replaceFileExt(std::string inputPath, std::string newExtention);
