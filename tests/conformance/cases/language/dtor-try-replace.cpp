/* cf-test
purpose = "A destructor handler can propagate a replacement exception without restarting member destruction."
clauses = ["except.handle", "except.pre", "except.ctor", "class.dtor"]
mode = "run"
result = 42
*/
int count;
struct Part { ~Part() { ++count; } };
struct Value {
  Part p;
  ~Value() noexcept(false) try {
    throw 40;
  } catch (int n) {
    throw n + 2;
  }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return count == 1 ? x : 1;
  }
  return 2;
}
