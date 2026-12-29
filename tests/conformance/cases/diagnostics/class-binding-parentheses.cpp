/* cf-test
purpose = "Parentheses preserve the restriction on evaluated parameters."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  int f(T x, int y = (x)) // cf-fail
  {
    return y;
  }
};
int main() { return X<int>{}.f(42); }
