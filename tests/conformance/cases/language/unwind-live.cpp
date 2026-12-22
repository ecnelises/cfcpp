/* cf-test
purpose = "Only live locals are destroyed when a later local destructor exits by throwing."
clauses = ["except.ctor"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct T {
  int i;
  ~T() noexcept(false) {
    n = 10 * n + i;
    if (i == 2)
      throw 42;
  }
};
int main() {
  try {
    T a{1};
    T b{2};
    T c{3};
  } catch (int x) {
    return n == 321 ? x : n;
  }
  return 1;
}
