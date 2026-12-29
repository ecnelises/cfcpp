/* cf-test
purpose = "Only the first occurrence of the parameter is in an unevaluated operand."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
template<class T> struct X {
  int f(T x, int y = (sizeof(x) + x)) // cf-fail
  {
    return y;
  }
};
int main() { return X<int>{}.f(38); }
