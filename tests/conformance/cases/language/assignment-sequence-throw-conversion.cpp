/* cf-test
purpose = "Skip the left conversion when the right conversion throws."
clauses = ["intro.execution", "expr.ass"]
mode = "run"
result = 42
[cxx26]
clauses = ["intro.execution", "expr.assign"]
*/
int n;
struct A {
  int x = 40;
  operator int &() {
    n = 10 * n + 1;
    return x;
  }
} a;
struct B {
  operator int() {
    n = 10 * n + 2;
    throw 1;
  }
};
int main() {
  try {
    a += B{};
  } catch (int) {
    return n + a.x;
  }
  return 1;
}
