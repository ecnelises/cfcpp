/* cf-test
purpose = "Apply operator arrow once before calling a static member template."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_staticcall.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_staticcall;
int seen;
struct A {
  template<int N> static int run(int v) { return N + v; }
};
struct Target {
  A a;
  A *operator->() {
    ++seen;
    return &a;
  }
};
int main() {
  Target x;
  int n = eval(x);
  return n + seen + 29;
}
