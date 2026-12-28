export module semantic_selected_values;
template<int... N> int total() { return (N + ... + 0); }
export inline int call() { return total<15, 25, 2>(); }
