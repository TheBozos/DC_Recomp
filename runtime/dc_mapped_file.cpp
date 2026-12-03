#include "dc_mapped_file.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace dc
{
    bool MappedFile::open(const std::filesystem::path &path)
    {
        close();
#ifdef _WIN32
        const HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                        FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            return false;
        LARGE_INTEGER size{};
        if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0)
        {
            CloseHandle(file);
            return false;
        }
        const HANDLE mapping = CreateFileMappingW(file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        CloseHandle(file); // the mapping keeps the file open
        if (!mapping)
            return false;
        void *view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
        CloseHandle(mapping); // the view keeps the mapping
        if (!view)
            return false;
        m_data = static_cast<const uint8_t *>(view);
        m_size = static_cast<size_t>(size.QuadPart);
#else
        const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (fd < 0)
            return false;
        struct stat info{};
        if (fstat(fd, &info) != 0 || info.st_size <= 0)
        {
            ::close(fd);
            return false;
        }
        void *view = mmap(nullptr, static_cast<size_t>(info.st_size), PROT_READ, MAP_PRIVATE, fd, 0);
        ::close(fd); // the mapping keeps the file open
        if (view == MAP_FAILED)
            return false;
        m_data = static_cast<const uint8_t *>(view);
        m_size = static_cast<size_t>(info.st_size);
#endif
        return true;
    }

    void MappedFile::close()
    {
        if (!m_data)
            return;
#ifdef _WIN32
        UnmapViewOfFile(m_data);
#else
        munmap(const_cast<uint8_t *>(m_data), m_size);
#endif
        m_data = nullptr;
        m_size = 0;
    }
}
