/* cf-test
purpose = "Instantiate an array element class before computing the iteration stride."
clauses = ["stmt.ranged", "temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct Row {
  T value;
};
int f(Row<int> (&a)[2]) {
  int s = 0;
  for (auto &x : a)
    s += x.value;
  return s;
}
int main() {
  Row<int> a[2] = {{20}, {22}};
  return f(a);
}
