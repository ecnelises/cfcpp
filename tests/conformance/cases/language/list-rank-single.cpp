/* cf-test
purpose = "One aggregate lvalue in a list can bind directly to a mutable reference"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct Y {
  int x;
};
int f(Y &&) { return 0; }
int f(Y &a) { return a.x; }
int main() {
  Y y{42};
  return f({y});
}
