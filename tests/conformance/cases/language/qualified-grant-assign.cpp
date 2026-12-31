/* cf-test
purpose = "Retain the ordinary qualified assignment operator path."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  A &operator=(const A &);
};
struct B {
  friend A &N::A::operator=(const A &);
};
} // namespace N
int main() { return 42; }
