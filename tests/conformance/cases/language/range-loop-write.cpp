/* cf-test
purpose = "Modify the referred elements of a class specialization through the loop variable."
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
void add(Row<int> &r) {
  for (auto &x : r)
    ++x;
}
int main() {
  Row<int> r{{18, 22}};
  add(r);
  return r.a[0] + r.a[1];
}
