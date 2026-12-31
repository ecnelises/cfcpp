/* cf-test
purpose = "Permit the constructor's own private parameter alias."
clauses = ["basic.lookup.unqual", "class.access"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A {
private:
  using I = int;

public:
  A(I);
};
class B {
  friend A::A(I);
};
int main() { return 42; }
