export module semantic_parameter_list_bad_array;
export template<class... U> struct List {};
export template<class... T> int f(List<T[2]...>) {
  return 36 + (sizeof(T) + ... + 0);
}
