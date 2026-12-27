/* cf-test
purpose = "A destructor handler catches an exception from a member after destruction of the remaining subobjects."
clauses = ["except.ctor", "except.handle", "except.pre", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
struct Part {
  int n;
  ~Part() noexcept(false) {
    trace = trace * 10 + n;
    if (n == 2)
      throw 42;
  }
};
struct Value {
  Part first{1}, second{2}, last{3};
  ~Value() noexcept(false) try {
    trace = 4;
  } catch (int) {
    trace = trace * 10 + 5;
  }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return trace == 43215 ? n : 1;
  }
  return 2;
}
