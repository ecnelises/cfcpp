/* cf-test
purpose = "Use the specialization returned by an overloaded subscript before its definition is needed by another client."
clauses = ["stmt.ranged", "temp.inst", "over.sub"]
mode = "run"
result = 42
*/
template<class T> struct Base {
  T a[2];
  T *begin() { return a; }
  T *end() { return a + 2; }
};
template<class T> struct V : Base<T> {};
template<class T> struct Map {
  T &operator[](int);
};
Map<V<int>> m;
int f() {
  int s = 0;
  for (auto x : m[0])
    s += x;
  return s;
}
V<int> r{{{20, 22}}};
template<class T> T &Map<T>::operator[](int) { return r; }
int main() { return f(); }
