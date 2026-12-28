export module semantic_value_deep;
export template<class T, T N, template<T V = N> class F> using Value = F<>;
