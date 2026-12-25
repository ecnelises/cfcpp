/* cf-test
purpose = "Tuple protocol bindings from a completed member cannot be captured by a later member."
clauses = ["basic.scope.block", "dcl.struct.bind", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
#include <utility>
struct Index {
  int decode(std::pair<int, int> data);
  int encode(int value);
};
int Index::decode(std::pair<int, int> data) {
  auto [it, more] = data;
  if (more) return 0;
  return (unsigned(it) << 1);
}
int Index::encode(int value) {
  auto read = [&](int n) {
    if (auto it = n; it != 0) return it;
    return 0;
  };
  return read(value);
}
int main() {
  Index index;
  return index.decode({18, 0}) + index.encode(6);
}
