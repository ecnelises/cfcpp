/* cf-test
purpose = "Exclude the static function for a member pointer pattern."
clauses = ["over.over", "class.static.mfct"]
mode = "run"
result = 42
*/
struct A {
  int f(int x) const { return x + 1; }
  static char f(char);
};
template<class T, class U> int g(T (U::*p)(T) const) { return (U{}.*p)(41); }
int main() { return g(&A::f); }
