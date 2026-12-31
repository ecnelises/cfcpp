/* cf-test
purpose = "Permit a private member alias in the parameter list."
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
  void f(I);
};
class B {
  friend void A::f(I);
};
int main() { return 42; }
