/* cf-test
purpose = "A target constructor that throws leaves no complete object to destroy in its delegating caller."
clauses = ["except.ctor", "except.handle", "except.pre", "class.base.init"]
mode = "run"
result = 42
*/
int trace;
struct Part {
  ~Part() { ++trace; }
};
struct Value {
  Part member;
  Value(int n) { throw n; }
  Value() try : Value(42) {
  } catch (...) {
    trace *= 2;
  }
  ~Value() { trace = -1; }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return trace == 2 ? x : 1;
  }
  return 2;
}
