/* cf-test
purpose = "Keep array identity for a braced reference with matching bound"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "run"
result = 42
*/
int main() {
  int a[] = {40, 2};
  int(&x)[2]{a};
  return x[0] + x[1];
}
