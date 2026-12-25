template<class T = char, class U = int> struct Inner;
template<class U = Inner<long>> struct Outer;
inline int check() { return sizeof(Outer<>*); }
