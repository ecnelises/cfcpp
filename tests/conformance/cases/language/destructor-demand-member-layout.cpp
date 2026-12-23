/* cf-test
purpose = "Do not destroy a member just to compute its enclosing class layout."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct X {
  ~X() { T::missing(); }
};
struct Node {
  X<Node> x;
};
int main() { return sizeof(Node) > 0 ? 42 : 1; }
