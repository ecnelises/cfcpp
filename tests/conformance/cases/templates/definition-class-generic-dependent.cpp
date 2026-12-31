/* cf-test
purpose = "Keep the local type of a member template dependent."
clauses = ["temp.dep.expr", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> int f(U t) {
    U v = t;
    return unknown(v);
  }
};
int main() { return 42; }
