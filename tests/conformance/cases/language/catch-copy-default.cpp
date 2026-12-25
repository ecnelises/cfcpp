/* cf-test
purpose = "A handler declared by value copy-initializes its parameter using the selected default argument."
clauses = ["except.handle", "class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(1) {}
  X(const X&, int v = 42) : n(v) {}
};
int main() {
  try {
    throw X{};
  } catch (X x) {
    return x.n;
  }
}
