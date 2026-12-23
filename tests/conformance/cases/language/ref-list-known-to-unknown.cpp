/* cf-test
purpose = "Preserve a known-bound lvalue through an unknown-bound reference"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "run"
result = 42
*/
int main() {
  int a[2]{40, 2};
  int(&r)[]{a};
  r[0] += 2;
  return a[0];
}
