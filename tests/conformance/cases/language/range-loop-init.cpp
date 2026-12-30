/* cf-test
purpose = "Preserve the init-statement before binding the range reference."
clauses = ["stmt.ranged", "stmt.pre"]
mode = "run"
result = 42
*/
template<class T> struct Row {
  T a[2];
  T *begin() & { return a; }
  T *end() & { return a + 2; }
  const T *begin() const & { return a; }
  const T *end() const & { return a + 2; }
};
int f(Row<int> &r) {
  int s = 0;
  for (int n = 1; int x : r)
    s += n * x;
  return s;
}
int main() {
  Row<int> r{{20, 22}};
  return f(r);
}
