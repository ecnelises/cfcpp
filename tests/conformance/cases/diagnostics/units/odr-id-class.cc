template<class T = int> struct Box;
inline int check() { return sizeof(Box<>*); }
