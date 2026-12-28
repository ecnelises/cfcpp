export module semantic_selected_ordinary_late;
int f(long n) { return int(n); }
export inline int call(int n) { return f(n); }
int f(int) { return 0; }
