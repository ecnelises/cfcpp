/* cf-test
purpose = "Visit members in reverse order and observe changes through internal pointers."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
void outside() {}
struct A {
  int *p;
  constexpr ~A() {
    if (*p != 42)
      outside();
  }
};
struct B {
  int *p;
  constexpr ~B() { *p = 42; }
};
struct X {
  int n = 0;
  A a{&n};
  B b{&n};
};
constexpr X x{};
int main() { return x.n + 42; }
