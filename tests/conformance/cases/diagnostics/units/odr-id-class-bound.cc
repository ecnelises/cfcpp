using Element = long;
template<class T = Element> struct Box;
inline int check() { return sizeof(Box<>*); }
