/* cf-test
purpose = "Nested subobjects in a const aggregate retain their mutable fields."
clauses = ["dcl.type.cv","dcl.stc"]
mode = "run"
result = 42
*/
struct Part {
  int n;
  mutable int m;
};
struct X {
  Part p[2];
};
int main() {
  const X x{{{1, 2}, {3, 4}}};
  x.p[1].m = 39;
  return x.p[1].m + x.p[1].n;
}
