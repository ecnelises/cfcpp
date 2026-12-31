/* cf-test
purpose = "An attributed structured binding introduces both names."
clauses = ["temp.local", "dcl.struct.bind"]
mode = "run"
result = 42
*/
struct Pair {
  int x;
  int y;
};
template<class T> int f(T arg) {
  [[maybe_unused]] auto [x, y] = Pair{arg, 0};
  return x + y;
}
int main() { return f(42); }
