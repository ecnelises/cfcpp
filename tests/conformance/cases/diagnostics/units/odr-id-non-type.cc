template<int V = 6 * 7> struct Box;
inline int check() { return sizeof(Box<>*); }
