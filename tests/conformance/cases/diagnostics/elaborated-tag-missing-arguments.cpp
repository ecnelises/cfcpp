/* cf-test
purpose = "A class-key on a pointer declaration cannot omit template arguments."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  T n;
};
struct X *p; // cf-fail
int main() { return 42; }
