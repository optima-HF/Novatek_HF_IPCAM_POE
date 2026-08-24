#ifndef SOURCE_SAFEC_H
#define SOURCE_SAFEC_H

#include <string.h>

#ifndef rsize_t
typedef size_t rsize_t;
#endif

static inline int memcpy_s(void *dest, rsize_t destsz, const void *src, rsize_t count)
{
	if (!dest || !src) {
		return -1;
	}
	if (count > destsz) {
		return -1;
	}
	memcpy(dest, src, count);
	return 0;
}

#endif
