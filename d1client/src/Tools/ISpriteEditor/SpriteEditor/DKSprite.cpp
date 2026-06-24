#include "DKSprite.h"
#include "SpkManager.h"
#include "ImwPlatformWindowDX11.h"
#include "ImwWindowManagerDX11.h"

#include <d3dcommon.h>
#include <d3d11.h>

using namespace ImWindow;

std::string getFilePathNoExt(std::string path)
{
	std::string filePath;
	size_t pos = path.find_last_of('.');
	if (pos != std::string::npos)
	{
		filePath = path.substr(0, pos);
	}

	return filePath;
}

std::string getFilePathExt(std::string path)
{
	std::string fileExt;
	size_t pos = path.find_last_of('.');
	if (pos != std::string::npos)
	{
		size_t len = path.length();
		fileExt = path.substr(pos + 1, len - 1);
	}

	return fileExt;
}

std::string replaceFileExt(std::string inputPath, std::string newExtention)
{
	std::string filePath;
	size_t pos = inputPath.find_last_of('.');
	if (pos != std::string::npos)
	{
		filePath = inputPath.substr(0, pos);
	}

	filePath += newExtention;

	return filePath;
}

DKSprite* DKSprite::create()
{
	DKSprite *sprite = new (std::nothrow) DKSprite();
	if (sprite)
	{
		return sprite;
	}

	return nullptr;
}

DKSprite* DKSprite::create(std::string spkFilePath, int index, int ppkIndex)
{
	DKSprite *sprite = new (std::nothrow) DKSprite();
	if (sprite)
	{
		// ÅÐ¶Ïºó×º
		bool ret = false;
		std::string fileExt = getFilePathExt(spkFilePath);
		if (fileExt == "spk") {
			ret = sprite->initFromSPK(spkFilePath, index);
		}
		else if (fileExt == ".sspk") {
			//ret = sprite->initFromSSPK(spkFilePath, index);
		}
		else if (fileExt == ".ispk") {
			//ret = sprite->initFromISPK(spkFilePath, index);
		}
		else if (fileExt == ".aspk") {
			//std::string ppkPath = replaceFileExt(spkFilePath, ".ppk");
			//ret = sprite->initFromASPK(spkFilePath, ppkPath, index, ppkIndex);
		}

		if (ret == true) {
			return sprite;
		}
	}

	return nullptr;
}

bool DKSprite::initFromRGB565RawData(unsigned short *tmpData, int width, int height)
{
	ImwWindowManagerDX11* pWindowManagerDX11 = (ImwWindowManagerDX11*)ImWindow::ImwWindowManager::GetInstance();

	ID3D11Device* _pDX11Device = pWindowManagerDX11->GetDX11Device();
	ID3D11DeviceContext* _pDX11DeviceContext = pWindowManagerDX11->GetDX11DeviceContext();

	D3D11_TEXTURE2D_DESC desc;
	ZeroMemory(&desc, sizeof(desc));
	desc.Width = width;
	desc.Height = height;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_B5G6R5_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags = 0;

	ID3D11Texture2D *pTexture = NULL;
	D3D11_SUBRESOURCE_DATA subResource;
	subResource.pSysMem = tmpData;
	subResource.SysMemPitch = desc.Width * 2;
	subResource.SysMemSlicePitch = 0;

	HRESULT hr;
	hr = _pDX11Device->CreateTexture2D(&desc, &subResource, &pTexture);
	assert(SUCCEEDED(hr));

	// Create texture view
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
	ZeroMemory(&srvDesc, sizeof(srvDesc));
	srvDesc.Format = DXGI_FORMAT_B5G6R5_UNORM;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = desc.MipLevels;
	srvDesc.Texture2D.MostDetailedMip = 0;
	hr = _pDX11Device->CreateShaderResourceView(pTexture, &srvDesc, &m_textureView);
	assert(SUCCEEDED(hr));

	pTexture->Release();

	return true;
}

bool DKSprite::initFromSPK(std::string spkFilePath, int index) {
	CSprite565* dkSprite = SpkManager::getInstance()->loadSPKItem(spkFilePath, index);

	int w = dkSprite->GetWidth();
	int h = dkSprite->GetHeight();

	if (w == 0 || h == 0) {
		return false;
	}

	int pitch = w * 2;

	m_width = w;
	m_height = h;

	unsigned short *tmpData = new unsigned short[w * h];
	memset(tmpData, 0, w * h * 2);
	dkSprite->Blt(tmpData, pitch);

	return this->initFromRGB565RawData(tmpData, w, h);
}

/*
bool DKSprite::initFromSSPK(std::string sspkFilePath, int index) {
	CShadowSpritePack* sspk = SpkManager::getInstance()->loadSSPK(sspkFilePath);

	CShadowSprite& dkSprite = sspk->Get(index);

	int w = dkSprite.GetWidth();
	int h = dkSprite.GetHeight();
	int pitch = w * 2;

	if (w == 0 || h == 0) {
		return this->init();
	}

	unsigned short *tmpData = new unsigned short[w * h];
	memset(tmpData, 0, w * h * 2);
	dkSprite.Blt(tmpData, pitch);

	return this->initFromRGB565RawData(tmpData, w, h);
}

bool DKSprite::initFromISPK(std::string ispkFilePath, int index) {
	CIndexSpritePack* sspk = SpkManager::getInstance()->loadISPK(ispkFilePath);

	CIndexSprite& dkSprite = sspk->Get(index);

	int w = dkSprite.GetWidth();
	int h = dkSprite.GetHeight();

	if (w == 0 || h == 0) {
		return this->init();
	}

	unsigned short *tmpData = new unsigned short[w * h];
	memset(tmpData, 0, w * h * 2);
	dkSprite.Blt(tmpData, w * 2);

	return this->initFromRGB565RawData(tmpData, w, h);
}

bool DKSprite::initFromASPK(std::string aspkFilePath, std::string ppkFilePath, int index, int ppkIndex) {
	CAlphaSpritePalPack* aspk = SpkManager::getInstance()->loadASPK(aspkFilePath);
	CAlphaSpritePal& dkSprite = aspk->Get(index);
	// load ppk
	MPalettePack* ppk = SpkManager::getInstance()->loadPPK(ppkFilePath);
	MPalette& palSprite = ppk->Get(ppkIndex);

	int w = dkSprite.GetWidth();
	int h = dkSprite.GetHeight();
	int pitch = w * 2;

	if (w == 0 || h == 0) {
		return this->init();
	}

	unsigned short *tmpData = new unsigned short[w * h];
	memset(tmpData, 0, w * h * 2);
	dkSprite.Blt(tmpData, pitch, palSprite);

	return this->initFromRGB565RawData(tmpData, w, h);
}
*/