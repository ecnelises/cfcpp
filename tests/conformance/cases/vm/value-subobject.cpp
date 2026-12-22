/* cf-test
purpose = "The bounds of a non-array member persist across template substitution"
clauses = ["temp.arg.nontype","expr.add"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
struct Pair {
  int x, y;
};
Pair pair{1, 42};
template <auto p> int read() {
  return *(p + 1); // cf-fail
}
int main() { return read<&pair.x>(); }
