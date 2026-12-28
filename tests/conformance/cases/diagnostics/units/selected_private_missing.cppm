export module selected_private_missing;
template<int N> int add(int n) { return n + N; }
export inline int call(int n) { return add<2>(n); }
