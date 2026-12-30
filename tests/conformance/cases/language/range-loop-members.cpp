/* cf-test
purpose = "Precedence of two member names excludes deleted free functions."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
template<class T> struct Base {
  T a[2];
  T *begin() { return a; }
  T *end() { return a + 2; }
};
template<class T> struct V : Base<T> {};
V<int> &get();
int *begin(V<int> &) = delete;
int *end(V<int> &) = delete;
int f() {
  int s = 0;
  for (auto x : get())
    s += x;
  return s;
}
V<int> r{{{20, 22}}};
V<int> &get() { return r; }
int main() { return f(); }
