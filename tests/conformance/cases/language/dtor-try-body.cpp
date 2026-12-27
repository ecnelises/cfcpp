/* cf-test
purpose = "A destructor handler runs after body locals, members and bases and rethrows the current exception on fallthrough."
clauses = ["except.ctor", "except.handle", "except.pre", "class.dtor"]
mode = "run"
result = 42
*/
int trace;
struct Mark {
  int n;
  ~Mark() { trace = trace * 10 + n; }
};
struct Base {
  ~Base() { trace = trace * 10 + 1; }
};
struct Value : Base {
  Mark part{2};
  ~Value() noexcept(false) try {
    Mark local{3};
    throw 42;
  } catch (int) {
    trace = trace * 10 + 4;
  }
};
int main() {
  try {
    Value v;
  } catch (int x) {
    return trace == 3214 ? x : 1;
  }
  return 2;
}
