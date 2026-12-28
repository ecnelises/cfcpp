export module semantic_parameter_list_bad_fixedclass;
export template<class... U> struct List {};
export template<class... A> struct X {
  template<class Y = int> int f(List<A...>) {
    return 36 + (sizeof(A) + ... + 0);
  }
};
