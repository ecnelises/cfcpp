export module semantic_parameter_list_bad_middle;
export template<class... U> struct List {};
export template<class... T> int f(List<int, T...>) {
  return 36 + (sizeof(T) + ... + 0);
}
