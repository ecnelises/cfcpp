/* cf-test
purpose = "Allow an empty list for a const-qualified void alias."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  using Empty = const void;
  Empty{};
  return 42;
}
