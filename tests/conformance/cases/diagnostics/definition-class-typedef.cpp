/* cf-test
purpose = "Recognize a fixed local typedef."
clauses = ["temp.dep.expr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct S {
  int f(T x) {
    typedef int I;
    I v = x;
    return missing(v); // cf-fail
  }
};
int main() { return 42; }
