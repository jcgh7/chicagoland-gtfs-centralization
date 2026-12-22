#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;

bool cleanHeader(const fs::path& filePath, bool& changed)
{
    std::ifstream input(filePath, std::ios::binary);
    if (!input) {
        std::cerr << "Could not open " << filePath << " for reading.\n";
        return false;
    }

    std::string contents((std::istreambuf_iterator<char>(input)),
                         std::istreambuf_iterator<char>());
    if (input.bad()) {
        std::cerr << "Could not read " << filePath << ".\n";
        return false;
    }

    const std::size_t headerEnd = contents.find('\n');
    const std::size_t headerLength =
        headerEnd == std::string::npos ? contents.size() : headerEnd;
    std::string cleanedHeader;
    cleanedHeader.reserve(headerLength);

    for (std::size_t i = 0; i < headerLength; ++i) {
        cleanedHeader.push_back(contents[i]);
        if (contents[i] == ',') {
            while (i + 1 < headerLength && contents[i + 1] == ' ') {
                ++i;
                changed = true;
            }
        }
    }

    if (!changed) {
        return true;
    }

    contents.replace(0, headerLength, cleanedHeader);
    std::ofstream output(filePath, std::ios::binary | std::ios::trunc);
    if (!output) {
        std::cerr << "Could not open " << filePath << " for writing.\n";
        return false;
    }
    output.write(contents.data(), static_cast<std::streamsize>(contents.size()));
    if (!output) {
        std::cerr << "Could not write " << filePath << ".\n";
        return false;
    }

    return true;
}

int main()
{
    std::error_code error;
    const fs::path currentDirectory = fs::current_path(error);
    if (error) {
        std::cerr << "Could not determine the current directory: "
                  << error.message() << '\n';
        return 1;
    }

    fs::path dataDirectory = currentDirectory / "build" / "metra";
    if (!fs::is_directory(dataDirectory, error) &&
        currentDirectory.filename() == "build") {
        dataDirectory = currentDirectory / "metra";
        error.clear();
    }
    if (error || !fs::is_directory(dataDirectory, error)) {
        std::cerr << "Could not find the build/metra directory.\n";
        return 1;
    }

    std::size_t updatedFiles = 0;
    for (const fs::directory_entry& entry : fs::directory_iterator(dataDirectory)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt") {
            continue;
        }

        bool changed = false;
        if (!cleanHeader(entry.path(), changed)) {
            return 1;
        }
        if (changed) {
            ++updatedFiles;
        }
    }

    std::cout << "Updated headers in " << updatedFiles << " file(s).\n";
    return 0;
}