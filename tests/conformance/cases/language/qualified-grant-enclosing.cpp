/* cf-test
purpose = "Search the member before the enclosing class of the grantor."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  using I = int;
  A(I);
};
struct C {
  using I = double;
  class B {
    friend A::A(I);
  };
};
int main() { return 42; }
