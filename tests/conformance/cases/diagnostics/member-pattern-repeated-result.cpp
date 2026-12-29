/* cf-test
purpose = "Reject two bodies with equivalent result spellings."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  int n;
};
template<class T> struct S f(T) { return {1}; }
template<class T> S f(T v) { return {v}; } // cf-fail
int main() { return 42; }
