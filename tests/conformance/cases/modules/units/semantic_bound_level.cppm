export module semantic_bound_level;
export template<class T, T N, template<class, T V = N> class F>
using Pick = F<unsigned>;
