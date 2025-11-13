#include "commonUEFI.h"

static inline void* memcpy(void* dst, const void* src, UINTN n) {
	UINT8* d = (UINT8*)dst;
	const UINT8* s = (UINT8*)src;
	for (UINTN i = 0; i < n; i++) {
	    d[i] = s[i];
	}
	return dst;
}

static inline void* memset(void* dst, int val, UINTN n) {
	UINT8* d = (UINT8*)dst;
	for (UINTN i = 0; i < n; i++) d[i] = val;
	return dst;
}

static inline UINT8 strncmp(CHAR8* str1, CHAR8* str2, UINTN n) {
	CHAR8* s1 = str1;
	CHAR8* s2 = str2;

	for (UINTN i = 0; i < n; i++) {
		if (*s1 != *s2 || *s1 == 0 || *s2 == 0) break;
		s1++;
		s2++;
	}

	if (*s1 == *s2) return 0;
	if (*s1 > *s2) return 1;
	return -1;
}

