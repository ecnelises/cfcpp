/* cf-test
purpose = "Wait for a containing type to be complete before querying its size."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  ~Box() { static_assert(sizeof(T) > 0); }
};
struct Node {
  Box<Node> x;
};
int main() {
  Node n;
  return 42;
}
