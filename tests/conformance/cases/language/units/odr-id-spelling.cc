using Element = signed;
template<class T = Element> struct Box;
inline int check() { return sizeof(Box<>*) ? 21 : 0; }
int peer() { return check(); }
