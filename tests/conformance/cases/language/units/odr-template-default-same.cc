template<int N = 20 + 1> int query();
template<int N> int query() { return N; }
inline int check() { return query<>(); }
int peer() { return check(); }
