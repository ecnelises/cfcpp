/* cf-test
purpose = "Reach a class with a defaulted trivial constructor."
clauses = ["stmt.switch", "class.ctor"]
mode = "run"
result = 42
*/
struct T {
  int i;
  T() = default;
};
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    T a;
    break;
  case 1: {
    set(a.i);
    return a.i;
  }
  }
  return 0;
}
int main() { return test(1); }
