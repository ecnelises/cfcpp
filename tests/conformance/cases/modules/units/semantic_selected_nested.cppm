export module semantic_selected_nested;
template<int N> int add(int n) { return n + N; }
export inline int call(int n) { return add<1>(add<2>(n)); }
