export module semantic_result_array;

export template <class T> constexpr auto &array_ref(T &x) { return x; }
