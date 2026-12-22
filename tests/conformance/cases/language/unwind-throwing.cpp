/* cf-test
purpose = "A destructor may propagate its exception to the surrounding handler."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  ~A() noexcept(false) { throw 42; }
};
int main() {
  try {
    A a;
  } catch (int value) {
    return value;
  }
  return 1;
}
