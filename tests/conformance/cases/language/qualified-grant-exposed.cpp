/* cf-test
purpose = "Use a public alias for a private class in a qualified grant."
clauses = ["class.access", "class.friend"]
mode = "run"
result = 42
*/
class O {
  struct A {
    A();
  };

public:
  using Alias = A;
};
class B {
  friend O::Alias::A();
};
int main() { return 42; }
