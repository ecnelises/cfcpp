/* cf-test
purpose = "A pointer template parameter refers to its static storage object"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
int x = 42;
template <auto p> struct V {
  static int get() { return *p; }
};
int main() { return V<&x>::get(); }
