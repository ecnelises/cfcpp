export module semantic_nested_args_bad_doubled;
export template<class... U> struct List {};
export template<class... T> int f(List<List<T...>, T>... p) {
  return 36 + (sizeof(T) + ... + 0);
}
