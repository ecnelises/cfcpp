template<class U> auto add(U left, int right) -> int { return left + right; }
template int add<int>(int, int);

template<class T> int stamp(T) { static int n = 0; return ++n; }
int peer() { return stamp(0); }
