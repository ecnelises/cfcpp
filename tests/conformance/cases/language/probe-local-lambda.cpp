/* cf-test
purpose = "An abandoned function type cannot add a capture to a lambda in the next function."
clauses = ["basic.scope.block", "expr.prim.lambda.capture", "expr.type.conv"]
mode = "run"
result = 42
*/
struct Pair { int first, second; };
int unpack(Pair data) {
  auto [it, more] = data;
  return (int(it) + more);
}

int main() {
  auto read = [&] {
    int it = 2;
    return it;
  };
  return unpack({21, 19}) + read();
}
