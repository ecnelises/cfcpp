export module semantic_member_pair_expression;
export template<int I, class T> struct Cell {
  T value;
};
export template<int... I> struct X {
  template<class... T> int check(Cell<I + 1, T>... v) {
    return (v.value + ... + 0);
  }
};
