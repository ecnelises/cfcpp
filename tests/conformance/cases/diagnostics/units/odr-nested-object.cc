template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer;
inline int value = sizeof(Outer<>*);
