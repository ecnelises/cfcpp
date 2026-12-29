/* cf-test
purpose = "A nested member class in a template observes the same hiding rule."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
template<class T> struct X {
  int M;
  struct Y {
    M a; // cf-fail
  };
};
int main() { return sizeof(X<int>::Y) ? 42 : 1; }
