/* cf-test
purpose = "An elaborated class name can bypass a non-dependent base member."
clauses = ["basic.lookup.unqual", "basic.lookup.elab"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
struct B {
  int M;
};
template<class T> struct X : B {
  using U = struct M;
  U x;
};
int main() { return X<int>{{1}, {42}}.x.a; }
