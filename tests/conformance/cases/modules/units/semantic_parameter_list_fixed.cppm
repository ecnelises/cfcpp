export module semantic_parameter_list_fixed;
export template<class... U> struct List {};
export template<class... T> int f(int, List<T...>) {
  return 36 + (sizeof(T) + ... + 0);
}
