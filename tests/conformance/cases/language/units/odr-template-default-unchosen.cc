template<int N = 42> int query(long);
inline int query(int x) { return x; }
inline int check() { return query(21); }
int peer() { return check(); }
