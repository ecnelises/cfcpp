/* cf-test
purpose = "Match a conversion to a pointer to const using a class alias."
clauses = ["class.conv.fct", "class.friend"]
mode = "run"
result = 42
*/
int r;
struct A {
  operator const int *() const;
};
using Alias = A;
class B {
  friend Alias::operator const int *() const;
  static constexpr int value = 42;
};
A::operator const int *() const { return &B::value; }
int main() {
  r = *static_cast<const int *>(A{});
  return r;
}
