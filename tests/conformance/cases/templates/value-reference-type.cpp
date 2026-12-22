/* cf-test
purpose = "A declared reference parameter can return a mutable alias of its referent"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
int x = 0;
template <int &T> struct Ref {
  static int &get() { return T; }
};
int main() {
  Ref<x>::get() = 42;
  return x;
}
