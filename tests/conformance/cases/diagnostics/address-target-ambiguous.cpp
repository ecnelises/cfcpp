/* cf-test
purpose = "Two equally viable operator targets keep the overload ambiguous."
clauses = ["over.over","over.match.oper"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int);
long f(long);
struct A {
  int operator<<(int (*)(int));
  int operator<<(long (*)(long));
};
int main() { return A{} << f; } // cf-fail
