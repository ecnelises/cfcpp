export module semantic_member_pair_constants;
export template<int I, int J> struct Type {};
export template<int... I> struct S {
  template<int... J> int f(Type<I, J>...) { return (J + ... + 0); }
};
