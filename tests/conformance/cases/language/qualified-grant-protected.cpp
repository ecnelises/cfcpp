/* cf-test
purpose = "Use the nominated member's access to a protected alias."
clauses = ["basic.lookup.unqual", "class.protected"]
mode = "run"
result = 42
*/
class Base {
protected:
  using I = int;
};
struct A : Base {
  A(I);
};
struct B {
  friend A::A(I);
};
int main() { return 42; }
