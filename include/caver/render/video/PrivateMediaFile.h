#pragma once
// Materialize a bounded resource range for a seekable media extractor.
// The temporary is private, unique, immediately unlinked and owned by the FD.
#include <cerrno>
#include <cstdlib>
#include <cstdint>
#include <fcntl.h>
#include <string>
#include <unistd.h>
#include <vector>
#include <algorithm>

namespace Caver { namespace Media {
constexpr size_t MaxSourceBytes = 128u * 1024u * 1024u;

template<class ReadRange>
int MaterializePrivateFile(const std::string& directory, size_t size, ReadRange readRange) {
    if (directory.empty() || directory.front() != '/' || !size || size > MaxSourceBytes)
        return -1;
    const std::string pattern = directory + "/media-XXXXXX";
    std::vector<char> filename(pattern.begin(), pattern.end());
    filename.push_back(0);
    std::vector<uint8_t> block(std::min<size_t>(size, 64u * 1024u));
    int fd = mkstemp(filename.data());
    if (fd < 0)
        return -1;
    if (unlink(filename.data()) != 0 || fcntl(fd, F_SETFD, FD_CLOEXEC) < 0) {
        close(fd);
        return -1;
    }
    for (size_t pos = 0; pos < size;) {
        const size_t count = std::min(block.size(), size - pos);
        if (!readRange(pos, block.data(), count)) {
            close(fd);
            return -1;
        }
        for (size_t done = 0; done < count;) {
            const ssize_t written = write(fd, block.data() + done, count - done);
            if (written < 0 && errno == EINTR)
                continue;
            if (written <= 0) {
                close(fd);
                return -1;
            }
            done += static_cast<size_t>(written);
        }
        pos += count;
    }
    if (lseek(fd, 0, SEEK_SET) < 0) {
        close(fd);
        return -1;
    }
    return fd;
}
}} // namespace Caver::Media
