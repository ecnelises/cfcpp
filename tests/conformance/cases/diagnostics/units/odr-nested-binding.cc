using Element = int;
template<class T = Element> using Erase = int;
template<class U = Erase<>> struct Outer;
inline int check() { return sizeof(Outer<>*); }
