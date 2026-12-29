/* cf-test
purpose = "A non-static data member needs an object to supply a value."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X {
  int f(int k = v) // cf-fail
  {
    return k;
  }
  T v;
};
int main() { return X<int>{42}.f(); }
