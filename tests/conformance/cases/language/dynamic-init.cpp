/* cf-test
purpose = "Ordered dynamic initialization and guarded local static initialization each execute once."
clauses = ["basic.start.dynamic","stmt.dcl"]
mode = "run"
result = 3
*/
int count;
int next() { return ++count; }
int a = next();
int b = next();
int local() { static int n = next(); return n; }
int main() {
    if (a != 1 || b != 2 || local() != 3 || local() != 3) return 1;
    return count;
}
