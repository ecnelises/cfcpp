export module semantic_bound_invalid;
export template<class T, template<T> class F> using Apply = F<42>;
