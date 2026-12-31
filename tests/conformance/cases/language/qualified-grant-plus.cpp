/* cf-test
purpose = "Preserve an operator overload with an explicit return type."
clauses = ["class.conv.fct"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  int operator+(int);
};
struct B {
  friend int N::A::operator+(int);
};
} // namespace N
int main() { return 42; }
