/* cf-test
purpose = "Check the member request from an unused free function."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  int f() {
    T t; // cf-fail
    return t.n;
  }
};
int go(M<T> &x) { return x.f(); }
struct O {
  int get() {
    M<T> x;
    return go(x);
  }
};
int main() { return 42; }
