export module semantic_member_bad_pair_reference;
export template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
export template<class... U> struct Left {
  template<class... V> int f(const U &...u, Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
