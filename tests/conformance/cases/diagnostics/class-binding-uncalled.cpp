/* cf-test
purpose = "The member need never be called to diagnose an invalid parameter use."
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
int main() { return sizeof(X<int>) ? 42 : 1; }
