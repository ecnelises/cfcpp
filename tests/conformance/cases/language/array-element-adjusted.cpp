/* cf-test
purpose = "Match an adjusted array parameter before and after completion."
clauses = ["basic.types", "dcl.fct"]
mode = "run"
result = 42
*/
struct S;
int first(S v[2]);
struct alignas(16) S {
  int i;
};
int first(S v[2]) { return v[0].i; }
int main() {
  S a[] = {{42}};
  return first(a);
}
