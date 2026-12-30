/* cf-test
purpose = "Retain the chosen complete object for an inline namespace-scope reference."
clauses = ["basic.def.odr", "class.temporary"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { live += 1; }
  ~A() { live -= 1; }
};
bool flag() { return true; }
inline const int &ref = flag() ? A(42).a : A(1).b;
int main() {
  int x = ref;
  return live == 1 ? x : 1;
}
