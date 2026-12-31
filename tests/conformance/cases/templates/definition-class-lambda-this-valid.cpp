/* cf-test
purpose = "Find a later static member in a closure capturing this."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    return [this]() { return get(42); }();
  }
  static int get(int x) { return x; }
};
int main() { return A<int>{}.f(42); }
