/* cf-test
purpose = "The implicit object pointer is unavailable even inside a size query."
clauses = ["dcl.fct.default", "expr.prim.this"]
mode = "diagnose"
code = "E.object.this"
*/
template<class T> struct X {
  int f(int k = sizeof(this->v)) // cf-fail
  {
    return k + 38;
  }
  T v;
};
int main() { return X<int>{}.f(); }
