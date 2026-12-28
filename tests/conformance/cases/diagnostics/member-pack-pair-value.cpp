/* cf-test
purpose = "Reject a mismatched enclosing constant at the second position."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int I, class T> struct Cell {
  T value;
};
template<int... I> struct X {
  template<class... T> int check(Cell<I, T>... v) {
    return (v.value + ... + 0);
  }
};
int main() {
  return X<1, 2>{}.check(Cell<1, int>{13}, Cell<3, short>{29}); // cf-fail
}
