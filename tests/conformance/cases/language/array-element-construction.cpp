/* cf-test
purpose = "Construct each element using the completed class definition."
clauses = ["basic.types", "class.ctor"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
struct S {
  int n;
  S() : n(21) {}
};
int main() {
  A a;
  return a[0].n + a[1].n;
}
