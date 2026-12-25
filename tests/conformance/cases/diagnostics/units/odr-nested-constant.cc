template<class T = int> struct Inner;
template<int N = sizeof(Inner<>*)> struct Outer;
inline int check() { return sizeof(Outer<>*); }
