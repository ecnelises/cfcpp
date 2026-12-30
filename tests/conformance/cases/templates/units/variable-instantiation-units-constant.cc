template<class T> constexpr T v = 21;
const int *address() { return &v<int>; }
