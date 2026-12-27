/* cf-test
purpose = "An exception from an array element reaches the enclosing destructor handler after earlier elements are destroyed."
clauses = ["except.ctor", "except.pre", "except.handle", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
struct Element {
  int n;
  ~Element() noexcept(false) {
    trace = trace * 10 + n;
    if (n == 2)
      throw 42;
  }
};
struct Value {
  Element items[3] = {{1}, {2}, {3}};
  ~Value() noexcept(false) try {} catch (...) { trace += 1000; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 1321 ? n : 1;
  }
  return 2;
}
