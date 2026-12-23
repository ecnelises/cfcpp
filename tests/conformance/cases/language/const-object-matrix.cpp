/* cf-test
purpose = "Propagate member mutability across both dimensions of a const array."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct X {
  int n;
  mutable int m;
};
int main() {
  const X data[2][3]{};
  data[0][1].m = 20;
  data[1][2].m = 22;
  return data[0][1].m + data[1][2].m;
}
