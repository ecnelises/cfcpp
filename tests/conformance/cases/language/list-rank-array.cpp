/* cf-test
purpose = "A list of two elements cannot initialize an array of one"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(const int (&)[1]) { return 0; }
int f(const int (&a)[2]) { return a[0] + a[1]; }
int main() { return f({40, 2}); }
