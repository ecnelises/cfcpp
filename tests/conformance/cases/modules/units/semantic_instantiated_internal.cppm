export module semantic_instantiated_internal;
template<int N> int inc(int x) { return x + N; }
export int calculate(int n) { return inc<2>(n); }
