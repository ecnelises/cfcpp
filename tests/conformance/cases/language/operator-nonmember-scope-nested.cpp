/* cf-test
purpose = "Skip all enclosing class scopes in a nested class function."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct A {
  bool operator==(const A &) const { return false; }
  int operator+(int) const { return 0; }
};
struct B {
  bool operator==(const B &) const { return false; }
  int operator+(int) const { return 0; }
};
struct S : A, B {
  struct Inner {
    static int test() {
      enum { v = 42 };
      return v == 42 ? 42 : 0;
    }
  };
};
int main() { return S::Inner::test(); }
