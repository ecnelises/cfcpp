/* cf-test
purpose = "Use the correct context at each step in a chain of implicit copy constructors."
clauses = ["class.copy.ctor","class.protected"]
mode = "run"
result = 42
*/
struct A {
  int n = 41;

protected:
  A() = default;
  A(const A &a) : n(a.n + 1) {}
};
struct B : A {};
struct C : B {};
int main() {
  C x;
  C y = x;
  return y.n;
}
