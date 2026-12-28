export module semantic_member_pair_count;
export template<int I, class T> struct Cell {
  T value;
};
export template<int... I> struct X {
  template<class... T> int check(Cell<sizeof...(I), T>... v) {
    return (v.value + ... + 0);
  }
};
