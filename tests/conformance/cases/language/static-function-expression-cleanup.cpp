/* cf-test
purpose = "Destroy a temporary receiver at the end of pointer initialization."
clauses = ["expr.ref", "class.temporary"]
mode = "run"
result = 42
*/
int alive;
int done;
struct A {
  A() { ++alive; }
  ~A() {
    --alive;
    ++done;
  }
  static int f(int n) { return n + 1; }
};
int main() {
  auto cb = A{}.f;
  return alive == 0 && done == 1 ? cb(41) : 0;
}
