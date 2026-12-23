/* cf-test
purpose = "An unknown bound can initialize fewer elements than a fixed bound"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int (&&a)[]) { return a[0]; }
int f(int (&&a)[2]) { return 0; }
int main() { return f({42}); }
