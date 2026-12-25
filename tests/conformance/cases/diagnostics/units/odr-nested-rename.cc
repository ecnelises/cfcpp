template<class T, class U = int> struct Inner;
template<class T, class U = Inner<T>> struct Outer;
template<class A, class B> struct Outer { int x; };
inline int check() { return sizeof(Outer<long>); }
