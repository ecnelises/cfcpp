/* cf-test
purpose = "A by-value constructor parameter is still alive inside the function handler and is destroyed once on propagation."
clauses = ["except.handle", "except.ctor", "except.pre", "expr.call"]
mode = "run"
result = 42
*/
int count, result;
struct Argument {
  int n;
  ~Argument() { ++count; }
};
struct Value {
  Value(Argument a) try { throw 2; }
  catch (int n) { result = count == 0 ? a.n + n : -1; }
};
int main() {
  try {
    Value v(Argument{40});
  } catch (...) {
    return count == 1 ? result : 1;
  }
  return 2;
}
