/* cf-test
purpose = "Initialize fewer elements when two array bounds both fit the list"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(const int (&a)[2]) { return a[0] + a[1]; }
int f(const int (&)[3]) { return 0; }
int main() { return f({40, 2}); }
