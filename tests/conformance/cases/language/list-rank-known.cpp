/* cf-test
purpose = "A known array bound wins if it initializes the same number of elements"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int (&&a)[]) { return 0; }
int f(int (&&a)[2]) { return a[0] + a[1]; }
int main() { return f({40, 2}); }
