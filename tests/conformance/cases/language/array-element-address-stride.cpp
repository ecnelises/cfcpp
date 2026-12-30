/* cf-test
purpose = "Use the completed row stride through a returned pointer to an array."
clauses = ["basic.types", "expr.sub"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
A *get();
struct alignas(16) S {
  int i;
};
static A rows[2];
A *get() { return rows; }
int main() {
  get()[1][1].i = 42;
  return rows[1][1].i;
}
