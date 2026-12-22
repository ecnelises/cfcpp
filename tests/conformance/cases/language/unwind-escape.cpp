/* cf-test
purpose = "A destructor exiting by throwing cancels a scalar return across a function boundary."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
struct T {
  ~T() noexcept(false) { throw 42; }
};
int f() {
  T t;
  return 0;
}
int main() {
  try {
    return f();
  } catch (int x) {
    return x;
  }
}
