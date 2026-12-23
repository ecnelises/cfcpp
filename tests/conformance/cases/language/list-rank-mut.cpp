/* cf-test
purpose = "A mutable lvalue reference cannot bind to an empty-list temporary"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct Y {};
int f(Y &) { return 0; }
int f(const Y &) { return 42; }
int main() { return f({}); }
