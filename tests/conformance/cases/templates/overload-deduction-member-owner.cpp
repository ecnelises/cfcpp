/* cf-test
purpose = "Deduce the owner, return type and parameter of a const member."
clauses = ["over.over", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct A {
  int f(int x) const { return x + 1; }
  int f(char) const;
};
template<class T, class U> int g(T (U::*p)(T) const) { return (U{}.*p)(41); }
int main() { return g(&A::f); }
