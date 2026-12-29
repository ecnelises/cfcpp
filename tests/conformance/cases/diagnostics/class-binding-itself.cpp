/* cf-test
purpose = "The current parameter may not provide its own value."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  int f(T x = x) // cf-fail
  {
    return x;
  }
};
int main() { return X<int>{}.f(); }
