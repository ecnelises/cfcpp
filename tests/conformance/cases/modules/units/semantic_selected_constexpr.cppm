export module semantic_selected_constexpr;
template<int N> constexpr int add(int n) { return n + N; }
export constexpr int f(int n) { return add<2>(n); }
