int n;
int seed() { return ++n + 40; }
template<class T> int v = seed();
int read() { return v<int>; }
