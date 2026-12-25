template<class Y, class U = Y> struct Box;
template<class T, class V> struct Box { char c; };
inline int check() { return sizeof(Box<int>); }
