/* cf-test
purpose = "Deduce the outer bound from a definition after an incomplete declaration."
clauses = ["basic.types", "dcl.array"]
mode = "run"
result = 42
*/
struct S;
extern S a[];
struct alignas(16) S {
  int i;
};
S a[] = {{20}, {22}};
int main() { return a[0].i + a[1].i; }
