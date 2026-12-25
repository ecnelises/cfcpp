/* cf-test
purpose = "Traversing a base does not complete the base's nested class argument or its recursively defaulted successors."
clauses = ["basic.lookup.argdep", "temp.inst", "temp.param"]
mode = "run"
result = 42
*/
template<class T> struct Link {};
template<class T> struct Shell {};
template<class T, class Next = Link<T>> struct Node;
template<class T, class Next> struct Node : Shell<Node<Next>> {
  friend int read(Node) { return 42; }
};
int main() {
  Node<int> root;
  return read(root);
}
