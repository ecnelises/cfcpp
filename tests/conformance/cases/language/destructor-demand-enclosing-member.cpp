/* cf-test
purpose = "Find a later member when instantiating a subobject destructor."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  ~Box() { T::check(); }
};
int n = 0;
struct Node {
  Box<Node> x;
  static void check() { n = 42; }
};
int main() {
  {
    Node v;
  }
  return n;
}
