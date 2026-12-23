/* cf-test
purpose = "Pointer indexing uses the completed element layout."
clauses = ["temp.inst","expr.add"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T value;
};
int get(const Box<int> *q) { return q[1].value; }
int main() {
  Box<int> a[2]{{1}, {42}};
  return get(a);
}
