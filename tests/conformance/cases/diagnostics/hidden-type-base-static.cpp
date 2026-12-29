/* cf-test
purpose = "A static member in a base class hides the global type."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
struct B {
  static constexpr int M = 2;
};
struct X : B {
  using A = M; // cf-fail
};
int main() { return sizeof(X::A) ? 42 : 1; }
