template<class T = long> int query();
template<class T> int query() { return 21; }
inline int check() { return query<int>(); }
int peer() { return check(); }
