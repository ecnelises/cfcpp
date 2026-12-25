template<class T> int scale(T v) { return v * 2; }
template int scale<int>(int);
template<class T> struct Box { int get(T n) { return 2 + n; } };
template struct Box<int>;
