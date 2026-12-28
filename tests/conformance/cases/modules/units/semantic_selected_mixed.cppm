export module semantic_selected_mixed;
template<class T> int f(T n) { return n + 1; }
int f(int n) { return n + 10; }
export inline int run(int n) { return f<int>(n) + f(n); }
