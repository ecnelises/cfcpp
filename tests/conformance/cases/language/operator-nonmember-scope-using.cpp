/* cf-test
purpose = "Merge two sets of inherited operators with using-declarations."
clauses = ["over.match.oper", "namespace.udecl"]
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
  using A::operator==;
  using B::operator==;
  bool test() { return *this == A{}; }
};
int main() { return S{}.test() ? 0 : 42; }
