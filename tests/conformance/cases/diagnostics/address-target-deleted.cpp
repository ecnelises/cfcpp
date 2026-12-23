/* cf-test
purpose = "Selecting a deleted function through an operator remains ill-formed."
clauses = ["over.over","dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
int f(int) = delete;
long f(long);
struct A {
  int operator<<(int (*)(int));
};
int main() { return A{} << f; } // cf-fail
