/* cf-test
purpose = "Supplying both arguments does not make the default valid."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  int f(T x, int y = x) // cf-fail
  {
    return y;
  }
};
int main() { return X<int>{}.f(1, 42); }
