#include "ManifestFileUtilities.h"
#include "ncutility/NcError.h"

#include <filesystem>
#include <fstream>

namespace nc::asset
{
auto BackupManifest(const std::filesystem::path& manifestPath) -> std::string
{
    if (!std::filesystem::exists(manifestPath))
    {
        throw std::runtime_error("Manifest file does not exist");
    }

    auto manifestSize = std::filesystem::file_size(manifestPath);
    auto manifestContents = std::string(manifestSize, '\0');
    auto file = std::ifstream{manifestPath, std::ios::binary};
    if (!file)
    {
        throw nc::NcError("Failed to open manifest file");
    }

    file.read(manifestContents.data(), manifestSize);
    if (!file)
    {
        throw nc::NcError("Failed to read manifest file");
    }

    return manifestContents;
}

auto RestoreManifest(const std::filesystem::path& manifestPath, const std::string& backup) -> void
{
    auto file = std::ofstream{manifestPath, std::ios::binary};
    if (!file)
    {
        throw nc::NcError("Failed to open manifest file for writing");
    }

    file.write(backup.data(), backup.size());
    if (!file)
    {
        throw nc::NcError("Failed to write manifest file");
    }
}
} // namespace nc::asset