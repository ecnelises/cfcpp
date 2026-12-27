/* cf-test
purpose = "A local handler in the constructor body does not prematurely destroy members or activate the function handler."
clauses = ["except.ctor", "except.handle", "except.pre"]
mode = "run"
result = 42
*/
int state;
struct Part { ~Part() { ++state; } };
struct Value {
  Part p;
  Value() try {
    try {
      throw 40;
    } catch (int x) {
      state += x;
    }
    throw 1;
  } catch (int y) {
    state += y;
  }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return n == 1 ? state : 1;
  }
  return 2;
}
