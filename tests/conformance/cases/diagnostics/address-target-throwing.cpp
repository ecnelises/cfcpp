/* cf-test
purpose = "A potentially throwing function cannot match a non-throwing operator target."
clauses = ["over.over","conv.fctptr"]
mode = "diagnose"
code = "E.sema"
*/
int f(int);
long f(long);
struct A {
  int operator<<(int (*)(int) noexcept);
};
int main() { return A{} << f; } // cf-fail
