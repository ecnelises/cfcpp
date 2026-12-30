/* cf-test
purpose = "Reject a set with no eligible member."
clauses = ["over.over", "temp.constr.constr"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class U> struct A {
  static int f(int x)
    requires(false)
  {
    return x + 1;
  }
  static char f(char x)
    requires(false)
  {
    return x;
  }
};
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(A<int>::f); } // cf-fail
