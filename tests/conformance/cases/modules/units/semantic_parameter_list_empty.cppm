export module semantic_parameter_list_empty;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>) {
  return 42 + (sizeof(T) + ... + 0);
}
