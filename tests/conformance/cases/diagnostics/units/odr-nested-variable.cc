template<class T = int> struct Inner;
template<class T = Inner<>> inline constexpr int value = 21;
inline int check() { return value<>; }
