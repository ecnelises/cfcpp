/* cf-test
purpose = "Respect an earlier friendship grant to the member's class."
clauses = ["basic.lookup.unqual", "class.friend"]
mode = "run"
result = 42
*/
struct A {
  void f(int);
};
class B {
  friend class A;
  using I = int;
  friend void A::f(I);
};
int main() { return 42; }
