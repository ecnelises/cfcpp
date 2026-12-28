export module semantic_member_bad_list_repeated;
export template<class A, class B> struct Pair {};
export template<class... T> struct List {};
export template<class... U> struct Left {
  template<class... V> int f(List<Pair<U, V>...>, V... v) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
