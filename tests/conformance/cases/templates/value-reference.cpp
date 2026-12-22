/* cf-test
purpose = "A deduced lvalue reference parameter designates its static variable"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
int x = 0;
template <auto &T> void set(int n) { T = n; }
int main() {
  set<x>(42);
  return x;
}
