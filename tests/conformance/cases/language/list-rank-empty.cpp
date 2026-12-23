/* cf-test
purpose = "Exclude class parameters that have no viable constructor for an empty list"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  explicit X(int) {}
};
struct Y {};
int f(X) { return 0; }
int f(Y) { return 42; }
int main() { return f({}); }
