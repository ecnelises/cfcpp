template<class T> T v = 10;
int *address() { return &v<int>; }
