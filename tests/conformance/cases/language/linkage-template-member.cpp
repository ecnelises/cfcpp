/* cf-test
purpose = "Allow member templates of a class declared within a C linkage specification."
clauses = ["dcl.link", "temp.pre"]
mode = "run"
result = 42
*/
extern "C" {
struct Op {
  template<class T> T add(T n) { return n + 2; }
};
}
int main() {
  Op op;
  return op.add(40);
}
