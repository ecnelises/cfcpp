export module semantic_selected_later;
template<class T> int f(T n) { return int(n) + 2; }
export inline int call(int n) { return f(n); }
int f(int n) { return n + 1; }
