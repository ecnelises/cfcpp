export module semantic_result_pointer;

export template <class T> auto *address(T &x) { return &x; }
