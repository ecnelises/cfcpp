/* cf-test
purpose = "Account for private inheritance in member parameter lookup."
clauses = ["basic.lookup.unqual", "class.access.base"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A : private Base {
  A(I);
};
struct B {
  friend A::A(I);
};
int main() { return 42; }
