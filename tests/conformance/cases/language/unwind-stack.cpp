/* cf-test
purpose = "Members are still destroyed in reverse order if the destructor body throws."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Add {
  int val;
  ~Add() { n = 10 * n + val; }
};
struct B {
  Add one{1};
  Add two{2};
  ~B() noexcept(false) { throw 21; }
};
int main() {
  try {
    B obj;
  } catch (int x) {
    return n + x;
  }
  return 1;
}
