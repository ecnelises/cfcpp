export module semantic_value_reference;
export template<class T, T &V> constexpr T read() { return V; }
