/* cf-test
purpose = "Deduce the declaring owner of an inherited name."
clauses = ["over.over", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  int f(int n) { return n + 1; }
  int f(char);
};
struct D : A {};
template<class T, class U> int g(T (U::*p)(T)) { return (D{}.*p)(41); }
int main() { return g(&D::f); }
