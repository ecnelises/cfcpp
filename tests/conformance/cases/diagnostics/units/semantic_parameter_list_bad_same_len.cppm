export module semantic_parameter_list_bad_same_len;
export template<class... U> struct List {};
export template<class... T> int f(List<T...>, T... u) {
  return 36 + (sizeof(u) + ... + 0);
}
