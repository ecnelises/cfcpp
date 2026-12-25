template<class T, int N = 21> struct Inner;
template<class T, class U = Inner<T>> int read(T);
inline int check() { return read(1); }
