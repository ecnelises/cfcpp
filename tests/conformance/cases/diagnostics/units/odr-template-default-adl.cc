namespace N {
struct Tag {};
template<class T, int N = 20 + 1> int query(T);
}
inline int check(N::Tag t) { return query(t); }
