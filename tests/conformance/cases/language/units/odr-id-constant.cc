constexpr int size = 21;
template<int N = size> struct Box;
inline int check() { return sizeof(Box<>*) ? size : 0; }
int peer() { return check(); }
