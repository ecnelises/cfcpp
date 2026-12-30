/* cf-test
purpose = "The template parameter's spelling does not become a class member."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
template<class T> int g() { return T::T::val; } // cf-fail
int main() { return g<B>(); }
