export module semantic_value_pack;
export template<class T, T... V> constexpr T sum = (V + ... + 0);
