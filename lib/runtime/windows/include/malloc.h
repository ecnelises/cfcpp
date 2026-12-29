#pragma once
#include <stdint.h>
#include <stdlib.h>

#define _HEAPEMPTY (-1)
#define _HEAPOK (-2)
#define _HEAPBADBEGIN (-3)
#define _HEAPBADNODE (-4)
#define _HEAPEND (-5)
#define _HEAPBADPTR (-6)
#define _FREEENTRY 0
#define _USEDENTRY 1

struct _heapinfo {
  int *_pentry;
  size_t _size;
  int _useflag;
};
using _HEAPINFO = _heapinfo;

extern "C" {
intptr_t _get_heap_handle();
int _heapwalk(_HEAPINFO *);
int _heapchk();
int _heapmin();
size_t _msize(void *);
void *_expand(void *, size_t);
void *_recalloc(void *, size_t, size_t);
void *_aligned_malloc(size_t, size_t);
void *_aligned_realloc(void *, size_t, size_t);
void *_aligned_recalloc(void *, size_t, size_t, size_t);
void *_aligned_offset_malloc(size_t, size_t, size_t);
void *_aligned_offset_realloc(void *, size_t, size_t, size_t);
void *_aligned_offset_recalloc(void *, size_t, size_t, size_t, size_t);
size_t _aligned_msize(void *, size_t, size_t);
void _aligned_free(void *);
}
