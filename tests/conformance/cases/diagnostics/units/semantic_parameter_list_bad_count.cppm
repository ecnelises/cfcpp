export module semantic_parameter_list_bad_count;
export template<int I, class T> struct Cell {
  T value;
};
export template<int... I> struct X {
  template<class... T> int check(Cell<sizeof...(I), T>... v) {
    return (v.value + ... + 0);
  }
};
