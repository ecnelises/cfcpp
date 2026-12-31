/* cf-test
purpose = "Use a type alias to qualify the move constructor."
clauses = ["class.friend", "class.copy.ctor"]
mode = "run"
result = 42
*/
int r;
struct A {
  A() = default;
  A(A &&);
};
using Alias = A;
class B {
  friend Alias::A(A &&);
  static constexpr int value = 42;
};
A::A(A &&) { r = B::value; }
int main() {
  A a;
  A b(static_cast<A &&>(a));
  return r;
}
