/* cf-test
purpose = "Bind a reference to a member of a trivially constructed class."
clauses = ["stmt.switch", "class.ctor"]
mode = "run"
result = 42
*/
struct S {
  int x;
};
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    S a;
    break;
  case 1: {
    set(a.x);
    return a.x;
  }
  }
  return 0;
}
int main() { return test(1); }
