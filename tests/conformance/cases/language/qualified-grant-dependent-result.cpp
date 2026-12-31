/* cf-test
purpose = "Match a conversion function on a substituted class."
clauses = ["class.conv.fct", "temp.friend"]
mode = "run"
result = 42
*/
struct A {
  operator int();
};
template<class T> class B {
  friend T::operator int();
  static constexpr int n = 42;
};
A::operator int() { return B<A>::n; }
int main() { return A{}; }
