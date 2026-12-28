export module semantic_bound_reverse;
export template<long V> struct Tag {};
export template<class T, T N> constexpr int get(Tag<N>) { return N; }
