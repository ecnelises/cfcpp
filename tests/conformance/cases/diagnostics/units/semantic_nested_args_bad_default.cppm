export module semantic_nested_args_bad_default;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, List<T...> = {}) {
  return 36 + (sizeof(T) + ... + 0);
}
