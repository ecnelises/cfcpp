/* cf-test
purpose = "Fall through into a default after dispatching across one declaration."
clauses = ["stmt.switch"]
mode = "run"
result = 42
*/
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    int x;
    x = 2;
  case 1:
    int y;
    y = 3;
  default:
    set(x);
    y = 0;
    return x + y;
  }
  return 1;
}
int main() { return test(1); }
