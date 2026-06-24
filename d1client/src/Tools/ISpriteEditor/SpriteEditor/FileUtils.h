#pragma once

#include <vector>
#include <unordered_map>

class FileUtils
{
public:

	static FileUtils* getInstance();

	bool FileUtils::init();

	void setDefaultResourceRootPath(const std::string& path);

	bool isAbsolutePath(const std::string& path) const;

	std::string normalizePath(const std::string& path) const;

	std::string fullPathForFilename(const std::string &filename) const;

	std::string getPathForFilename(const std::string& filename) const;

	std::string getFullPathForDirectoryAndFilename(const std::string& directory, const std::string& filename) const;

	virtual std::vector<std::string> listFiles(const std::string& dirPath) const;

	bool isDirectoryExist(const std::string& dirPath) const;

	bool isDirectoryExistInternal(const std::string& dirPath) const;

protected:

	bool isFileExistInternal(const std::string& strFilePath) const;

private:
	std::string _defaultResRootPath;

	static FileUtils* s_sharedFileUtils;
};