/* cf-test
purpose = "Only the most-derived destructor's handler protects destruction of the shared virtual base."
clauses = ["except.ctor", "except.handle", "except.pre", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
struct Root {
  ~Root() noexcept(false) {
    trace = trace * 10 + 1;
    throw 42;
  }
};
struct Middle : virtual Root {
  ~Middle() noexcept(false) try { trace = trace * 10 + 2; }
  catch (...) { trace = -1; }
};
struct Value : Middle {
  ~Value() noexcept(false) try { trace = 3; }
  catch (int) { trace = trace * 10 + 4; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 3214 ? n : 1;
  }
  return 2;
}
