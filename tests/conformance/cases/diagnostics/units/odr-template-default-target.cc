constexpr int size(int) { return 42; }
template<class T, int N = size(T{})> int query(T);
inline int check() { return query(0); }
