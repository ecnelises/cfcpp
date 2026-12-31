/* cf-test
purpose = "Check a scalar captured by reference."
clauses = ["expr.prim.lambda.capture", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace U {
struct X {
  int n = 42;
};
int get(X a) { return a.n; }
int get(X a, int b) { return a.n + b; }
} // namespace U
template<class T> struct A {
  int f(T t) {
    int n = 42;
    return [&n]() { return get(n); }(); // cf-fail
  }
};
int main() { return 42; }
