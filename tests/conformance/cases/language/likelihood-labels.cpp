/* cf-test
purpose = "Allow hints on statements and labels and identical hints in distinct lists"
clauses = ["dcl.attr.likelihood", "dcl.attr.fallthrough"]
mode = "run"
result = 42
*/
int f(int n) {
  if (n == 0) [[unlikely]] { return 0; }
  switch (n) {
  case 1: n += 40; [[fallthrough]];
  [[likely]] case 2: ++n; break;
  [[unlikely]] default: return 0;
  }
  [[likely]] [[likely]] return n;
}
int main() { return f(1); }
