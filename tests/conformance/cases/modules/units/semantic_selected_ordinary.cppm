export module semantic_selected_ordinary;
int f(int n) { return n; }
int f(long n) { return int(n) + 1; }
export inline int call(int n) { return f(n) + f(long(n)); }
