/* cf-test
purpose = "A nearer type alias still hides an outer class."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct A {
  static constexpr int n = 42;
};
using X = A;
int main() {
  using X = int;
  return X::n; // cf-fail
}
