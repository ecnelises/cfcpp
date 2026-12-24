/* cf-test
purpose = "Initialize a range loop variable with a storage attribute."
clauses = ["dcl.attr.indet", "basic.indet"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[] = {42};
  for ([[indeterminate]] int x : a)
    return x;
  return 1;
}
