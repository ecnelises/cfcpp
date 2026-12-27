/* cf-test
purpose = "An ordinary try block inside a destructor ends before the members are destroyed."
clauses = ["except.pre", "except.handle", "class.dtor"]
mode = "run"
result = 42
*/
int seen;
struct Part { ~Part() noexcept(false) { throw 42; } };
struct Value {
  Part p;
  ~Value() noexcept(false) {
    try {
      return;
    } catch (...) {
      ++seen;
    }
  }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return seen == 0 ? x : 1;
  }
  return 2;
}
