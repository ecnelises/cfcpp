/* cf-test
purpose = "A one-element list ranks its scalar conversion"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int x) { return x; }
int f(long) { return 0; }
int main() { return f({42}); }
