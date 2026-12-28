export module semantic_selected_empty_values;
template<int... N> int total() { return (N + ... + 42); }
export inline int call() { return total<>(); }
