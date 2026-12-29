/* cf-test
purpose = "A class definition cannot complete a tag introduced as a union."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  union S *p;
};
class S { // cf-fail
  int x;
};
int main() { return 42; }
