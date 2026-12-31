/* cf-test
purpose = "Search base classes of the member before the granting scope."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Base {
  using I = int;
};
struct A : Base {
  void f(I);
};
class B {
  using I = double;
  friend void A::f(I);
};
int main() { return 42; }
