template<class T, class U = T, int Count = 3> struct Box;
inline int check() { return sizeof(Box<long>*); }
