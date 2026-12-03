// A file mapped read-only into memory: its pages are read from the disk when first touched, so opening a large file
// costs nothing up front.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>

namespace dc
{
    class MappedFile
    {
    public:
        MappedFile() = default;
        ~MappedFile() { close(); }
        MappedFile(const MappedFile &) = delete;
        MappedFile &operator=(const MappedFile &) = delete;

        // Maps the whole file; false (and empty) when it cannot be opened or is empty.
        bool open(const std::filesystem::path &path);
        void close();

        const uint8_t *data() const { return m_data; }
        size_t size() const { return m_size; }
        bool empty() const { return m_size == 0; }

    private:
        const uint8_t *m_data = nullptr;
        size_t m_size = 0;
    };
}
