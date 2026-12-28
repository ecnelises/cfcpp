export module semantic_nested_args_bad_bound;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, int (&x)[sizeof...(T)]) {
  return x[0] + x[1];
}
