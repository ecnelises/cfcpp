/* cf-test
purpose = "Find a nested qualifier in the constructor parameter list."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  struct X {
    using I = int;
  };
  A(X::I);
};
class B {
  friend A::A(X::I);
};
int main() { return 42; }
