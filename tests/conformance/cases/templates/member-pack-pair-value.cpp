/* cf-test
purpose = "Deduce element types while checking the class constant at each index."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<int I, class T> struct Cell {
  T value;
};
template<int... I> struct X {
  template<class... T> int check(Cell<I, T>... v) {
    return (v.value + ... + 0);
  }
};
int main() { return X<1, 2>{}.check(Cell<1, int>{13}, Cell<2, short>{29}); }
