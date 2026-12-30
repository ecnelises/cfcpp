/* cf-test
purpose = "Write through an array reference that decays to a pointer."
clauses = ["over.built", "conv.array"]
mode = "run"
result = 42
*/
using A = int[1];
struct X {
  A a{0};
  operator A &() { return a; }
};
int main() {
  X x;
  *x = 42;
  return x.a[0];
}
