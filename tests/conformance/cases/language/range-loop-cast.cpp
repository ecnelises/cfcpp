/* cf-test
purpose = "Look up accessors on the named range after binding a const xvalue."
clauses = ["stmt.ranged", "dcl.init.ref"]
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
  for (const auto &x : static_cast<const Row<int> &&>(r))
    s += x;
  return s;
}
int main() {
  Row<int> r{{15, 27}};
  return f(r);
}
