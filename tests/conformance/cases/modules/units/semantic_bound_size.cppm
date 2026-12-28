export module semantic_bound_size;
export template<decltype(sizeof(1)) N> struct Store {
  char bytes[N];
};
export template<decltype(sizeof(1)) N = 21> using Double = Store<N * 2>;
