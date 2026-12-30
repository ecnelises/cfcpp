/* cf-test
purpose = "Keep the temporary receiver alive until the end of the calling full-expression."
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
int call(int (*p)(int)) { return alive == 1 ? p(41) : 1; }
int main() {
  int v = call(A{}.f);
  return done == 1 ? v : 2;
}
