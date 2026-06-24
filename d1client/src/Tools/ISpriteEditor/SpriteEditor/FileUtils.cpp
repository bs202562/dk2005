#include "FileUtils.h"
#include "tinydir/tinydir.h"

#include <regex>
#include <assert.h>
#include <Shlobj.h>
#include <cstdlib>
#include <regex>
#include <sstream>
#include <Windows.h>

// Implement FileUtils
FileUtils* FileUtils::s_sharedFileUtils = nullptr;

FileUtils* FileUtils::getInstance()
{
	if (s_sharedFileUtils == nullptr)
	{
		s_sharedFileUtils = new FileUtils();
		if (!s_sharedFileUtils->init())
		{
			delete s_sharedFileUtils;
			s_sharedFileUtils = nullptr;
			printf("ERROR: Could not init CCFileUtilsWin32");
		}
	}
	return s_sharedFileUtils;
}

bool FileUtils::init()
{
	// set current file path
	char curPath[2048] = {};
	GetCurrentDirectory(2048, curPath);

	std::string path = curPath;

	replace(path.begin(), path.end(), '\\', '/');

	setDefaultResourceRootPath(path);

	return true;
}

bool FileUtils::isAbsolutePath(const std::string& strPath) const
{
	if ((strPath.length() > 2
		&& ((strPath[0] >= 'a' && strPath[0] <= 'z') || (strPath[0] >= 'A' && strPath[0] <= 'Z'))
		&& strPath[1] == ':') || (strPath[0] == '/' && strPath[1] == '/'))
	{
		return true;
	}
	return false;
}

std::string FileUtils::normalizePath(const std::string& path) const
{
	std::string ret;
	// Normalize: remove . and ..
	ret = std::regex_replace(path, std::regex("/\\./"), "/");
	ret = std::regex_replace(ret, std::regex("/\\.$"), "");

	size_t pos;
	while ((pos = ret.find("..")) != std::string::npos && pos > 2)
	{
		size_t prevSlash = ret.rfind("/", pos - 2);
		if (prevSlash == std::string::npos)
			break;

		ret = ret.replace(prevSlash, pos - prevSlash + 2, "");
	}
	return ret;
}

std::string FileUtils::fullPathForFilename(const std::string &filename) const
{
	if (filename.empty())
	{
		return "";
	}

	if (isAbsolutePath(filename))
	{
		return normalizePath(filename);
	}

	// Get the new file name.
	const std::string newFilename(filename);

	std::string fullpath;

	fullpath = this->getPathForFilename(newFilename);

	if (!fullpath.empty())
	{
		// Using the filename passed in as key.
		return fullpath;
	}

	// The file wasn't found, return empty string.
	return "";
}

std::string FileUtils::getPathForFilename(const std::string& filename) const
{
	std::string file = filename;
	std::string file_path = "";
	size_t pos = filename.find_last_of("/");
	if (pos != std::string::npos)
	{
		file_path = filename.substr(0, pos + 1);
		file = filename.substr(pos + 1);
	}

	// searchPath + file_path + resourceDirectory
	std::string path = _defaultResRootPath;
	path += file_path;

	path = getFullPathForDirectoryAndFilename(path, file);

	return path;
}

std::string FileUtils::getFullPathForDirectoryAndFilename(const std::string& directory, const std::string& filename) const
{
	// get directory+filename, safely adding '/' as necessary
	std::string ret = directory;
	if (directory.size() && directory[directory.size() - 1] != '/') {
		ret += '/';
	}
	ret += filename;
	ret = normalizePath(ret);

	// if the file doesn't exist, return an empty string
	if (!isFileExistInternal(ret)) {
		ret = "";
	}
	return ret;
}

bool FileUtils::isFileExistInternal(const std::string& strFilePath) const
{
	if (strFilePath.empty())
	{
		return false;
	}

	std::string strPath = strFilePath;
	if (!isAbsolutePath(strPath))
	{ // Not absolute path, add the default root path at the beginning.
		strPath.insert(0, _defaultResRootPath);
	}

	DWORD attr = GetFileAttributesA(strPath.c_str());
	bool t1 = attr == INVALID_FILE_ATTRIBUTES;
	bool t2 = (attr & FILE_ATTRIBUTE_DIRECTORY);

	if (t1)
		return false;   //  not a file
	return true;
}

std::vector<std::string> FileUtils::listFiles(const std::string& dirPath) const
{
	std::string fullpath = fullPathForFilename(dirPath);
	std::vector<std::string> files;
	if (isDirectoryExist(fullpath))
	{
		tinydir_dir dir;
#ifdef UNICODE
		unsigned int length = MultiByteToWideChar(CP_UTF8, 0, &fullpath[0], (int)fullpath.size(), NULL, 0);
		if (length != fullpath.size())
		{
			return files;
		}
		std::wstring fullpathstr(length, 0);
		MultiByteToWideChar(CP_UTF8, 0, &fullpath[0], (int)fullpath.size(), &fullpathstr[0], length);
#else
		std::string fullpathstr = fullpath;
#endif
		if (tinydir_open(&dir, &fullpathstr[0]) != -1)
		{
			while (dir.has_next)
			{
				tinydir_file file;
				if (tinydir_readfile(&dir, &file) == -1)
				{
					// Error getting file
					break;
				}

#ifdef UNICODE
				std::wstring path = file.path;
				length = WideCharToMultiByte(CP_UTF8, 0, &path[0], (int)path.size(), NULL, 0, NULL, NULL);
				std::string filepath;
				if (length > 0)
				{
					filepath.resize(length);
					WideCharToMultiByte(CP_UTF8, 0, &path[0], (int)path.size(), &filepath[0], length, NULL, NULL);
				}
#else
				std::string filepath = file.path;
#endif
				if (file.is_dir)
				{
					filepath.append("/");
				}
				files.push_back(filepath);

				if (tinydir_next(&dir) == -1)
				{
					// Error getting next file
					break;
				}
			}
		}
		tinydir_close(&dir);
	}
	return files;
}

bool FileUtils::isDirectoryExistInternal(const std::string& dirPath) const
{
	unsigned long fAttrib = GetFileAttributes((dirPath).c_str());
	if (fAttrib != INVALID_FILE_ATTRIBUTES &&
		(fAttrib & FILE_ATTRIBUTE_DIRECTORY))
	{
		return true;
	}
	return false;
}

bool FileUtils::isDirectoryExist(const std::string& dirPath) const
{
	assert(!dirPath.empty());

	if (isAbsolutePath(dirPath))
	{
		return isDirectoryExistInternal(normalizePath(dirPath));
	}

	std::string fullpath;
	// searchPath + file_path + resourceDirectory
	fullpath = fullPathForFilename(dirPath);
	if (isDirectoryExistInternal(fullpath))
	{
		return true;
	}

	return false;
}

void FileUtils::setDefaultResourceRootPath(const std::string& path)
{
	if (_defaultResRootPath != path)
	{
		_defaultResRootPath = path;
		if (!_defaultResRootPath.empty() && _defaultResRootPath[_defaultResRootPath.length() - 1] != '/')
		{
			_defaultResRootPath += '/';
		}
	}
}
