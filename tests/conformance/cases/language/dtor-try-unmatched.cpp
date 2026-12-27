/* cf-test
purpose = "An exception from a base destructor can bypass all handlers without destroying the base again."
clauses = ["except.ctor", "except.pre", "except.handle", "class.dtor"]
mode = "run"
result = 42
*/
int count;
struct Base {
  ~Base() noexcept(false) {
    ++count;
    throw 42;
  }
};
struct Value : Base {
  ~Value() noexcept(false) try {} catch (long) { count += 10; }
};
int main() {
  try {
    Value v;
  } catch (int n) {
    return count == 1 ? n : 1;
  }
  return 2;
}
