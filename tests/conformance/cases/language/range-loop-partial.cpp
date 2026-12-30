/* cf-test
purpose = "Select a partial specialization before choosing the access protocol."
clauses = ["stmt.ranged", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Row;
template<class T> struct Row<T *> {
  int a[2];
  int *begin() { return a; }
  int *end() { return a + 2; }
};
int f(Row<int *> &r) {
  int s = 0;
  for (auto x : r)
    s += x;
  return s;
}
int main() {
  Row<int *> r{{19, 23}};
  return f(r);
}
