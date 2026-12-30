template<class T> int v = 0;
template<class U> int v<U *> = 10;
int *address() { return &v<int *>; }
