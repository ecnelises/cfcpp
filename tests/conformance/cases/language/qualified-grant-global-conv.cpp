/* cf-test
purpose = "Accept a conversion preceded by a global qualifier."
clauses = ["class.conv.fct"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  operator int();
};
struct B {
  friend ::N::A::operator int();
};
} // namespace N
int main() { return 42; }
