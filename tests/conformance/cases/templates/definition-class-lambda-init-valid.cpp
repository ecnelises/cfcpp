/* cf-test
purpose = "Find a later static member through a fixed init-capture."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    return [n = 42]() { return get(n); }();
  }
  static int get(int x) { return x; }
};
int main() { return A<int>{}.f(42); }
