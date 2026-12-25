template<class T = signed> struct Box;
template<class U> struct Outer;
inline int check() { return sizeof(Outer<Box<>>*); }
