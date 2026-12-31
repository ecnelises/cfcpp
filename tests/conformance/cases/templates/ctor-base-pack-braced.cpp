/* cf-test
purpose = "Keep a braced base pack initializer followed by the constructor body."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
template <int N> struct Base {
  int n;
  Base(int i) : n(i + N) {}
};
template <int... I> struct Row : Base<I>... {
  template <class... T> Row(T... v) : Base<I>{v}... {}
};
int main() {
  Row<0, 1> row{20, 21};
  return row.Base<0>::n + row.Base<1>::n;
}
