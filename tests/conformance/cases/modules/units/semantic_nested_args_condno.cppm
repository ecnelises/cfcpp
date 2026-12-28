export module semantic_nested_args_condno;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>) noexcept(sizeof...(T) == 2) {
  return 36 + (sizeof(T) + ... + 0);
}
