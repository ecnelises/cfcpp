/* cf-test
purpose = "A list of one scalar lvalue binds an appropriate reference"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(const int &n) { return n; }
int f(int &&n) { return 0; }
int main() {
  int n = 42;
  return f({n});
}
