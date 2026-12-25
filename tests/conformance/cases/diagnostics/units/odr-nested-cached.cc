template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer;
inline int check() { return sizeof(Outer<Inner<int>>*) + sizeof(Outer<>*); }
