// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently, but
// are changed infrequently
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
// Windows Header Files:
#include <windows.h>

// Compile time hashing (Thanks to Xanvier)
template <unsigned int V>
static constexpr unsigned int compiler_stringhash_template = V;
static constexpr unsigned int compiler_stringhash(char const* str) {
    if (str == NULL) return 0;

    char* _str = ((char*)str);
    unsigned int result = -1;

    while (*_str != 0) {
        result = result * 0x21 + (unsigned int)(*_str);
        _str = _str + 1;
    }

    return result;
}

#define CT_bStringHash(s) compiler_stringhash_template<compiler_stringhash(s)>

// Compile time version of Attrib_StringToKey (0x454640) and Attrib_StringToLowerCaseKey (0x4549B0). Both return 0 for an empty string
static constexpr void compiler_vlthash_mix(unsigned int& a, unsigned int& b, unsigned int& c) {
    a -= b; a -= c; a ^= c >> 13;
    b -= c; b -= a; b ^= a << 8;
    c -= a; c -= b; c ^= b >> 13;
    a -= b; a -= c; a ^= c >> 12;
    b -= c; b -= a; b ^= a << 16;
    c -= a; c -= b; c ^= b >> 5;
    a -= b; a -= c; a ^= c >> 3;
    b -= c; b -= a; b ^= a << 10;
    c -= a; c -= b; c ^= b >> 15;
}

static constexpr unsigned int compiler_vlthash(char const* str, bool lowercase) {
    if (str == NULL || *str == 0) return 0;

    unsigned int length = 0;
    while (str[length] != 0) length++;

    unsigned int v[3] = { 0x9E3779B9, 0x9E3779B9, 0xABCDEF00 };
    unsigned int i = 0;

    for (; i < length; i++) {
        unsigned int pos = i % 12;
        unsigned int ch = (unsigned char)str[i];
        if (lowercase && ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';

        // The last block keeps the lowest byte of the third value for the length
        if (pos >= 8 && i - pos + 12 > length) pos++;
        v[pos / 4] += ch << (pos % 4 * 8);

        if (i % 12 == 11) compiler_vlthash_mix(v[0], v[1], v[2]);
    }

    v[2] += length;
    compiler_vlthash_mix(v[0], v[1], v[2]);

    return v[2];
}

#define CT_Attrib_StringToKey(s) compiler_stringhash_template<compiler_vlthash(s, false)>
#define CT_Attrib_StringToLowerCaseKey(s) compiler_stringhash_template<compiler_vlthash(s, true)>

// TODO: reference additional headers your program requires here
