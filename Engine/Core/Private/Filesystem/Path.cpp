#include "Neyrx/Core/FileSystem/Path.h"




std::filesystem::path Neyrx::GetEngineRootDirectory()
{
	return NEYRX_ENGINE_ROOT;
}




std::filesystem::path Neyrx::GetSaveDirectory()
{
	const auto savePath = GetEngineRootDirectory() / "Save";

	std::filesystem::create_directories(savePath);

	return savePath;
}