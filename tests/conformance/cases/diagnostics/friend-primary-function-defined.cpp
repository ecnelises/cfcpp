/* cf-test
purpose = "Diagnose a friend definition after a namespace definition."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int f(T) { return 42; }
struct Y {
  template<class T> friend int f(T) { // cf-fail
    return 42;
  }
};
int main() { return f(Y{}); }
