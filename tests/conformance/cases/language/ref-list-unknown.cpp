/* cf-test
purpose = "Deduce the temporary bound when initializing an unknown-bound array reference"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "run"
result = 42
*/
int main() {
  const int(&x)[] = {40, 2};
  return x[0] + x[1];
}
