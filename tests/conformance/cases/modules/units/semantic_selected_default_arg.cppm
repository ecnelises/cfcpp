export module semantic_selected_default_arg;
template<class T> int plus(T n) { return n + 2; }
export int call(int n = plus(40)) { return n; }
