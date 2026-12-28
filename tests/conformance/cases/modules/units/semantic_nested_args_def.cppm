export module semantic_nested_args_def;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, int x = sizeof...(T)) {
  return 34 + x + (sizeof(T) + ... + 0);
}
