#include "Compression.h"

#include <cstring>
#include <DeCruncher/vendor/Zlib/zlib.h>
#include <stdexcept>

using namespace DeCruncher;

std::vector<uint8_t> DeCruncher::Compression::Decompress(const uint8_t* data, size_t size)
{
    z_stream strm{};
    memset(&strm, 0, sizeof(strm));
    if (inflateInit2(&strm, 16 + MAX_WBITS) != Z_OK)
        throw std::runtime_error("Failed to initialize decompression");

    strm.avail_in = static_cast<unsigned int>(size);
    strm.next_in = const_cast<uint8_t*>(data);

    std::vector<uint8_t> decompressedData;
    unsigned char outBuffer[4096]{};

    int ret = 0;
    while (strm.avail_in > 0)
    {
        strm.avail_out = sizeof(outBuffer);
        strm.next_out = outBuffer;

        ret = inflate(&strm, Z_NO_FLUSH);
        if (ret == Z_STREAM_ERROR || ret == Z_DATA_ERROR || ret == Z_MEM_ERROR)
        {
            inflateEnd(&strm);
            throw std::runtime_error("Decompression failed");
        }

        decompressedData.insert(decompressedData.end(), outBuffer, outBuffer + (sizeof(outBuffer) - strm.avail_out));
    }

    inflateEnd(&strm);
    return decompressedData;
}