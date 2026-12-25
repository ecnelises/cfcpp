template<int V = 21> struct Box;
#define SIZE(V) sizeof(Box<V>*)
inline int check() { return SIZE(21) + SIZE(); }
