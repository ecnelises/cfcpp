/* cf-test
purpose = "Allow repeated hints and fallthrough in a single list from N4950"
clauses = ["dcl.attr.likelihood", "dcl.attr.fallthrough"]
mode = "run"
years = [23, 26]
result = 42
*/
int main() {
  switch (42) {
  case 42: [[fallthrough, fallthrough]];
  [[likely, likely]] default: return 42;
  }
}
