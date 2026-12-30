#include <lz4.h>
#include <lz4frame.h>
#include <cstring>

int main() {
    const char input[] = "Buck2";
    char encoded[128], output[sizeof input];
    int size = LZ4_compress_default(input, encoded, sizeof input, sizeof encoded);
    return LZ4_versionNumber() != LZ4_VERSION_NUMBER ||
           LZ4F_getVersion() != LZ4F_VERSION || size <= 0 ||
           LZ4_decompress_safe(encoded, output, size, sizeof output) != sizeof input ||
           std::memcmp(input, output, sizeof input);
}
