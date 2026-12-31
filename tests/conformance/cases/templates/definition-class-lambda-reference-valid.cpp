/* cf-test
purpose = "Bind a fixed argument captured by reference."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int n = t;
    return [&n]() { return get(n); }();
  }
  static int get(int x) { return x; }
};
int main() { return A<int>{}.f(42); }
