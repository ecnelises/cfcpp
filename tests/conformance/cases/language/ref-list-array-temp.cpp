/* cf-test
purpose = "Materialize a fixed-bound array temporary from an element list"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "run"
result = 42
*/
int main() {
  const int(&x)[2] = {40, 2};
  return x[0] + x[1];
}
