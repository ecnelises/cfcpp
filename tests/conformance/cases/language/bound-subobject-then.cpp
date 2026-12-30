/* cf-test
purpose = "Construct only the selected owner of two equivalent member projections."
clauses = ["class.temporary", "expr.cond"]
mode = "run"
result = 42
*/
int calls = 0, count = 0;
struct A {
  int n;
  ~A() { ++count; }
};
int choose() { return ++calls; }
const int &r = choose() ? A{42}.n : A{1}.n;
int main() { return !count && calls == 1 ? r : 1; }
