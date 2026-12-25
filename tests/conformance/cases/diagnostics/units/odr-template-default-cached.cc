template<int N = 20 + 1> int query();
inline int check() { return query<21>() + query<>(); }
