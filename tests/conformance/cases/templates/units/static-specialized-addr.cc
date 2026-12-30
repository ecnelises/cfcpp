template<class T> struct Cell { static int n; static int read() { return n; } };
using C = Cell<int>;
template<> int C::n;
template<> int Cell<int>::n = 41;
int *get() { return &C::n; }
