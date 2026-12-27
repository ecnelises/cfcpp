/* cf-test
purpose = "Clean up the body locals and members once before a constructor handler changes the exception."
clauses = ["except.ctor", "except.handle", "except.pre"]
mode = "run"
result = 42
*/
int trace;
struct Part {
  int n;
  ~Part() { trace = trace * 10 + n; }
};
struct Value {
  Part a{1};
  Value() try {
    Part local{2};
    throw 40;
  } catch (int x) {
    if (trace == 21)
      throw x + 2;
  }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return trace == 21 ? x : 1;
  }
  return 2;
}
