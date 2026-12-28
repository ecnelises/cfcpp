export module semantic_nested_args_bad_qual;
export template<class... U> struct List {};
export template<class... T> int f(const volatile List<T...> *) {
  return 36 + (sizeof(T) + ... + 0);
}
