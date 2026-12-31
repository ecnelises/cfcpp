/* cf-test
purpose = "Recognize a class alias of a fundamental type."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  using I = int;
  int f(T t) {
    I v = t;
    return unknown(v); // cf-fail
  }
};
int main() { return 42; }
