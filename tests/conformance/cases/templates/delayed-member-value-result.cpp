/* cf-test
purpose = "Use a known result type when checking a call to a delayed member."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  int f() {
    T t;
    return t.n;
  }
};
struct O {
  M<T> m;
  O() = default;
  int use() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() {
  O o;
  return o.use();
}
