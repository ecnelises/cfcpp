/* cf-test
purpose = "Reject repeated definitions when no part of the signature depends on the enclosing head."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class U> friend int f(U) { // cf-fail
    return 42;
  }
};
int main() {
  X<int> x;
  X<double> y;
  return f(1);
}
