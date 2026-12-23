/* cf-test
purpose = "An operator cannot supply a target with an incompatible function result."
clauses = ["over.over","over.match.oper"]
mode = "diagnose"
code = "E.sema"
*/
int f(int);
long f(long);
struct A {
  int operator<<(void (*)(long));
};
int main() { return A{} << f; } // cf-fail
