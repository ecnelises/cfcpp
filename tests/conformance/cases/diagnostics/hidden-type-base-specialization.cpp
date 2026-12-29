/* cf-test
purpose = "A concrete template specialization used as a base contributes its field."
clauses = ["basic.lookup.unqual", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct B {
  int M;
};
template<class T> struct X : B<int> {
  M a; // cf-fail
};
int main() { return X<int>{{4}, 42}.a; }
