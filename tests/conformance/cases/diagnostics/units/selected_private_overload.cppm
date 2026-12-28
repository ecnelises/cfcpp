export module selected_private_overload;
template<class T> int f(T n) { return n + 2; }
export inline int call(int n) { return f(n); }
export int f(int *p) { return *p; }
