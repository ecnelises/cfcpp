/* cf-test
purpose = "An arbitrary dependent base contributes no member to unqualified lookup at definition."
clauses = ["basic.lookup.unqual", "temp.dep"]
mode = "run"
result = 42
*/
using M = int;
template<class T> struct X : T {
  M a;
};
struct B {
  int M;
};
int main() { return X<B>{{4}, 42}.a; }
