/* cf-test
purpose = "A failure in a base initializer destroys earlier bases and skips members before the constructor handler."
clauses = ["except.pre", "except.ctor", "except.handle", "class.base.init"]
mode = "run"
result = 42
*/
int trace;
struct Base { ~Base() { trace = 1; } };
struct Second {
  Second() { throw 42; }
  ~Second() { trace = -1; }
};
struct Part { Part() { trace = -2; } };
struct Value : Base, Second {
  Part member;
  Value() try : Second() {
  } catch (...) {
    trace *= 2;
  }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 2 ? n : 1;
  }
  return 2;
}
