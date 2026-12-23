/* cf-test
purpose = "An empty list has identity rank for a scalar parameter"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct Y {};
int f(Y) { return 0; }
int f(int x) { return x + 42; }
int main() { return f({}); }
