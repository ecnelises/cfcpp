template<class A, class U = A> int query(A);
template<class T, class V> int query(T x) { return V(x); }
inline int check() { return query(21); }
int peer() { return check(); }
