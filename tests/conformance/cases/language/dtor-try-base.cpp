/* cf-test
purpose = "The direct base destructor handles a failure destroying its own base before the most-derived handler runs."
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
struct Middle : Root {
  ~Middle() noexcept(false) try { trace = trace * 10 + 2; }
  catch (...) { trace = trace * 10 + 4; }
};
struct Value : Middle {
  ~Value() noexcept(false) try { trace = 3; }
  catch (int) { trace = trace * 10 + 5; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 32145 ? n : 1;
  }
  return 2;
}
