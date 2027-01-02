/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804C858.c
 * Original SHA-256: 6bf34183555c919109550adb88b6490b2d15044b19edf10996c6a96c4a65a919
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

extern u8 data_02003CB0[];
extern u32 DecodeDictionaryEntries(const u8 *source, void *destination,
                         u16 first, u16 count);
extern u16 CountDictionaryEntries(const u8 *source);
extern void CpuFastSet(const void *source, void *destination, u32 control);

/* Complete [0x0804C858, 0x0804C888): 48 bytes, 19 instructions. */
void func_0804C858(const u8 *source, void *destination)
{
    u8 *buffer = data_02003CB0;
    u16 count;

    DecodeDictionaryEntries(source, buffer, 0, 0);
    count = CountDictionaryEntries(source);
    CpuFastSet(buffer, destination, count << 4);
}
