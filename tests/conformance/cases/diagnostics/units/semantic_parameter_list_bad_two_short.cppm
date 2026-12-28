export module semantic_parameter_list_bad_two_short;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, List<T...>) {
  return 36 + (sizeof(T) + ... + 0);
}
