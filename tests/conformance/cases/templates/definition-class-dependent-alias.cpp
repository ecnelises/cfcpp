/* cf-test
purpose = "Leave a member type alias dependent on the enclosing class."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  using I = T;
  int f(T t) {
    I v = t;
    return unknown(v);
  }
};
int main() { return 42; }
