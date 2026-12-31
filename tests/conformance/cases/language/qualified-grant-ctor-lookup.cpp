/* cf-test
purpose = "Prefer the class alias of the qualified constructor."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A {
  using I = int;
  A(I);
};
class B {
  using I = double;
  friend A::A(I);
};
int main() { return 42; }
