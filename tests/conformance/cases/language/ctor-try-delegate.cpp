/* cf-test
purpose = "A completed delegating target is destroyed as a complete object before its delegating constructor's handler."
clauses = ["except.ctor", "except.handle", "except.pre", "class.base.init"]
mode = "run"
result = 42
*/
int trace;
struct Part {
  ~Part() { trace = trace * 10 + 2; }
};
struct Value {
  Part member;
  Value(int) {}
  Value() try : Value(0) {
    throw 42;
  } catch (...) {
    trace = trace * 10 + 3;
  }
  ~Value() { trace = trace * 10 + 1; }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return trace == 123 ? x : 1;
  }
  return 2;
}
