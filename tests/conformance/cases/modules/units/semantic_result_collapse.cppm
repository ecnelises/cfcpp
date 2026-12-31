export module semantic_result_collapse;

export template <class T> auto &&borrow(T &x) { return x; }
