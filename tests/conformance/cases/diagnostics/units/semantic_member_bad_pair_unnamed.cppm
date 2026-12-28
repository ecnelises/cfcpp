export module semantic_member_bad_pair_unnamed;
export template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
export template<class... U> struct Left {
  template<class... V> int f(U..., Pair<U, V>... p) {
    return (sizeof(p) + ... + 30);
  }
};
