/* cf-test
purpose = "Inspect the completed external array type without defining the object."
clauses = ["basic.types", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S;
extern S a[2];
struct alignas(16) S {
  int i;
};
int main() {
  static_assert(sizeof(a) == sizeof(S) * 2);
  return 42;
}
