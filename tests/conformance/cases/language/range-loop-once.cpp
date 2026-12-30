/* cf-test
purpose = "Evaluate the function returning the range exactly once."
clauses = ["stmt.ranged", "intro.execution"]
mode = "run"
result = 42
*/
int calls = 0;
template<class T> struct Row {
  T a[2];
  T *begin() & { return a; }
  T *end() & { return a + 2; }
  const T *begin() const & { return a; }
  const T *end() const & { return a + 2; }
};
Row<int> &source();
int f() {
  int s = 0;
  for (auto x : source())
    s += x;
  return s;
}
Row<int> row{{20, 22}};
Row<int> &source() {
  ++calls;
  return row;
}
int main() { return f() == 42 && calls == 1 ? 42 : 0; }
