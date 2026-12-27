/* cf-test
purpose = "A locally handled exception in the destructor body does not destroy subobjects until the body actually exits."
clauses = ["except.pre", "except.handle", "class.dtor"]
mode = "run"
result = 42
*/
int state;
struct Part { ~Part() { ++state; } };
struct Value {
  Part p;
  ~Value() noexcept(false) try {
    try {
      throw 40;
    } catch (int n) {
      if (!state)
        state = n;
    }
    throw 1;
  } catch (int n) {
    state += n;
    return;
  }
};
int main() {
  { Value v; }
  return state;
}
