/* cf-test
purpose = "The parameter hides a static member of the same name."
clauses = ["dcl.fct.default", "basic.scope.param"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  static constexpr int x = 42;
  int f(T x, int k = x) // cf-fail
  {
    return k;
  }
};
int main() { return X<int>{}.f(3); }
