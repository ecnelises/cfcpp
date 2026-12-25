/* cf-test
purpose = "An inherited member specialization permits a subsequent pointer-to-member conversion."
clauses = ["over.over", "conv.mem", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  template<class T> int get(T v) { return n + v; }
};
struct Box : Base {};
int main() {
  int (Box::*p)(int) = &Box::get;
  Box b{{40}};
  return (b.*p)(2);
}
