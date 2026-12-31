/* cf-test
purpose = "Check an init-capture of a cast to a fixed scalar."
clauses = ["expr.prim.lambda.capture"]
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
    return [x = static_cast<int>(t)]() { return get(x); }(); // cf-fail
  }
};
int main() { return 42; }
