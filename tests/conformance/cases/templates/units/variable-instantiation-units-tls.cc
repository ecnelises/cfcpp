template<class T> thread_local T v = 17;
int *address() { return &v<int>; }
