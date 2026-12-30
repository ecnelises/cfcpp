/* cf-test
purpose = "Instantiate the base of a specialization first used through a reference parameter."
clauses = ["stmt.ranged", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Base {
  T a[2];
  T *begin() { return a; }
  T *end() { return a + 2; }
};
template<class T> struct V : Base<T> {};
int f(V<int> &v) {
  int s = 0;
  for (auto x : v)
    s += x;
  return s;
}
V<int> r{{{20, 22}}};
int main() { return f(r); }
