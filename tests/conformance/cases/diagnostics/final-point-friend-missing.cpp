/* cf-test
purpose = "Reject an unresolved dependent call after the associated set is exhausted."
clauses = ["temp.dep.candidate", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int read(T *p) { return leaf(p); } // cf-fail
struct Container {
  struct Key;
  inline static int n = read((Key *)0);
};
int main() { return Container::n; }
