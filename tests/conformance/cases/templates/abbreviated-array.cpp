/* cf-test
purpose = "An invented parameter supplies the element type of an array reference."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
*/
int sum(auto (&x)[2]) { return x[0] + x[1]; }
int main() {
  int a[] = {40, 2};
  return sum(a);
}
