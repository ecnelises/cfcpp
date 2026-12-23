/* cf-test
purpose = "Reject a repeated static specifier on a namespace-scope definition."
clauses = ["class.static","dcl.stc"]
mode = "diagnose"
code = "E.member.definition"
*/
template <class T> struct X {
  static int n;
};
template <class T> static int X<T>::n = 42; // cf-fail
int main() { return X<int>::n; }
