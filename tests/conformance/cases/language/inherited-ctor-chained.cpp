/* cf-test
purpose = "Bypass deleted intermediate defaults along a chain of inherited constructors."
clauses = ["class.inhctor.init", "class.base.init"]
mode = "run"
result = 42
*/
struct A {
  int x;
  constexpr A(int i) : x(i) {}
};
struct B : A {
  using A::A;
  B() = delete;
  int y = 3;
};
struct C : B {
  using B::B;
  int z = y + x;
};
static_assert(C(39).z == 42);
int main() { return C(39).z; }
