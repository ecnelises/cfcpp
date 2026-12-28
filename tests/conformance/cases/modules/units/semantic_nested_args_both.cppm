export module semantic_nested_args_both;
export template<class... U> struct List {};
export template<class... T> int f(List<T...> a, List<T...> b) {
  return 34 + sizeof(a) + sizeof(b) + (sizeof(T) + ... + 0);
}
