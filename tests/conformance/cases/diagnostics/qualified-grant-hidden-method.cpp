/* cf-test
purpose = "Do not retry lookup outside the member's class after a type mismatch."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.member.definition"
*/
using I = int;
struct A {
  using I = double;
  void f(int);
};
class B {
  friend void A::f(I); // cf-fail
};
int main() { return 42; }
