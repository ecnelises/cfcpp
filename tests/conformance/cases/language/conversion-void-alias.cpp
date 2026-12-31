/* cf-test
purpose = "Convert an empty initializer through a void alias."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  using Empty = void;
  Empty();
  return 42;
}
