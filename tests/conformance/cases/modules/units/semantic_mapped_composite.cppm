export module semantic_mapped_composite;
export template<int N>
concept Positive = N > 0;
export template<class V>
concept Inner = Positive<sizeof(V)>;
export template<class U>
concept Mid = Inner<U>;
export template<class T>
concept Outer = Mid<T>;
