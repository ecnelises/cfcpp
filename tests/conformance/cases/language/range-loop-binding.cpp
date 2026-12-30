/* cf-test
purpose = "Decompose a record obtained from the iterator protocol of a class template."
clauses = ["stmt.ranged", "dcl.struct.bind"]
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
struct Pair {
  int a, b;
};
int f(Row<Pair> &r) {
  int s = 0;
  for (auto [a, b] : r)
    s += a + b;
  return s;
}
int main() {
  Row<Pair> r{{{10, 11}, {9, 12}}};
  return f(r);
}
