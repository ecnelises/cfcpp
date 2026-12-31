/* cf-test
purpose = "Retain parameter matching after an explicit global qualifier."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace A {
int f(double);
}
struct B {
  friend int ::A::f(double);
};
int main() { return 42; }
