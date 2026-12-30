/* cf-test
purpose = "Preserve access through a public alias in an elaborated type."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct B {
    struct C {
      int n = 42;
    };
  };

public:
  using T = B;
};
int main() {
  struct A::T::C a;
  return a.n;
}
