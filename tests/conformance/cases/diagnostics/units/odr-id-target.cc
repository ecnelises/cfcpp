namespace Left { constexpr int read() { return 42; } }
using Left::read;
template<int V = read()> struct Box;
inline int check() { return sizeof(Box<>*); }
