/* cf-test
purpose = "An immovable parameter survives until the constructor handler exits and is destroyed once."
clauses = ["except.handle", "expr.call", "class.temporary", "except.ctor"]
mode = "run"
result = 42
*/
int count, result;
struct Argument {
  int n;
  Argument(int x) : n(x) {}
  Argument(const Argument &) = delete;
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
