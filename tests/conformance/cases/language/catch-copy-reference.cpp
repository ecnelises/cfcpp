/* cf-test
purpose = "A handler declared by reference binds directly without evaluating the copy constructor's defaults."
clauses = ["except.handle", "class.copy.ctor"]
mode = "run"
result = 42
*/
int count;
struct X {
  int n;
  X() : n(42) {}
  X(const X&, int v = ++count) : n(v) {}
};
int main() {
  try {
    throw X{};
  } catch (const X& x) {
    return x.n + count;
  }
}
