/* cf-test
purpose = "Apply the completed stride in pointer increment."
clauses = ["basic.types", "expr.add"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
struct alignas(16) S {
  int i;
};
int main() {
  A a[2]{};
  A *p = a;
  ++p;
  (*p)[1].i = 42;
  return a[1][1].i;
}
