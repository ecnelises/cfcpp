/* cf-test
purpose = "Diagnose two friend definitions of one primary."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> friend int f(T) { return 42; }
};
struct Y {
  template<class T> friend int f(T) { // cf-fail
    return 42;
  }
};
int main() { return f(X{}); }
