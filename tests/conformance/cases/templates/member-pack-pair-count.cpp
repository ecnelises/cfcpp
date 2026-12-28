/* cf-test
purpose = "Preserve the query for the entire class pack while deducing the member elements."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<int I, class T> struct Cell {
  T value;
};
template<int... I> struct X {
  template<class... T> int check(Cell<sizeof...(I), T>... v) {
    return (v.value + ... + 0);
  }
};
int main() { return X<1, 2>{}.check(Cell<2, int>{13}, Cell<2, short>{29}); }
