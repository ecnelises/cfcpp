/* cf-test
purpose = "A member default may not compute a value from an earlier parameter."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  int f(T x, T y = x + 1) // cf-fail
  {
    return y;
  }
};
int main() { return X<int>{}.f(41); }
