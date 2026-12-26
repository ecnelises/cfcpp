#include <new>

int *make_values() { return new int[2]{17, 25}; }
void release_aligned(void *p) { ::operator delete(p, std::align_val_t(128)); }
