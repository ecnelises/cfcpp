/* cf-test
purpose = "Ranking of arrays of distinct element types uses element conversion"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int (&&a)[]) { return a[0]; }
int f(double (&&a)[]) { return 0; }
int main() { return f({42}); }
