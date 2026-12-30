int n;
int seed() { return ++n + 40; }
template<class T> int v = seed();
template int v<int>;
