#ifndef BASE64DECODER_H
#define BASE64DECODER_H

#include <cstdint>
#include <cstddef>

class Base64Decoder {
public:
    /**
     * Calculate the maximum size of the output buffer required to decode a given base64 string.
     * This does not decode the input.
     */
    static size_t calculateDecodedSize(size_t base64Length);

    /**
     * Decode base64 input into the given output buffer.
     * @param input         - base64 encoded char* buffer
     * @param inputLength   - length of base64 encoded data
     * @param outputBuffer  - pointer to pre-allocated buffer of size >= calculateDecodedSize()
     * @param outputLength  - will be filled with the number of decoded bytes
     * @return true if decoding is successful, false if invalid input or buffer too small
     */
    static bool decode(const char* input, size_t inputLength, uint8_t* outputBuffer, size_t& outputLength);

private:
    static const uint8_t decodeTable[256];
};

#endif // BASE64DECODER_H
