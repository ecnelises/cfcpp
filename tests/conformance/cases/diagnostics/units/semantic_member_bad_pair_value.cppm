export module semantic_member_bad_pair_value;
export template<int I, class T> struct Cell {
  T value;
};
export template<int... I> struct X {
  template<class... T> int check(Cell<I, T>... v) {
    return (v.value + ... + 0);
  }
};
