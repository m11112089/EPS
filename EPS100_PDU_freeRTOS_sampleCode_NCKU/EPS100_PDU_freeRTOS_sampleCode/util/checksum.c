#include "checksum.h"




uint8_t checksumOperation(
    uint8_t checksumData,
    uint8_t byte,
    checksumModeList_t checksumMode
)
{
    switch (checksumMode) {
        case XOR_MODE:
            checksumData ^= byte;
            break;
        default:
            break;
    }
    return checksumData;
}
