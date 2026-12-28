export module semantic_parameter_list_bad_outer;
export template<class... U> struct List {};
export template<class... A> struct X {
  template<class... T> int f(List<A...>, T... t) {
    return 36 + (sizeof(T) + ... + 0);
  }
};
