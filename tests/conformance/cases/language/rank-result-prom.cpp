/* cf-test
purpose = "Favor promotion after a common user-defined conversion"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  operator short() const { return 42; }
};
int f(int i) { return i; }
int f(long) = delete;
int main() { return f(X{}); }
