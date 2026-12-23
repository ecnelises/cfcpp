/* cf-test
purpose = "Prefer an rvalue reference to the same materialized class"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
struct Y {};
int f(const Y &) { return 0; }
int f(Y &&) { return 42; }
int main() { return f({}); }
