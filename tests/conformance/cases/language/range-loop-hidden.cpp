/* cf-test
purpose = "Complete a specialization before finding the hidden friends of a class without members."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace n {
template<class T> struct R {
  friend T *begin(R &x) { return x.a; }
  friend T *end(R &x) { return x.a + 2; }
  T a[2];
};
} // namespace n
n::R<int> &get();
int f() {
  int s = 0;
  for (auto x : get())
    s += x;
  return s;
}
n::R<int> r{{20, 22}};
n::R<int> &get() { return r; }
int main() { return f(); }
