/* cf-test
purpose = "Accept different iterator and sentinel types after completion."
clauses = ["stmt.ranged", "over.match.oper"]
mode = "run"
result = 42
*/
struct Last {
  int *p;
};
bool operator!=(int *p, Last end) { return p != end.p; }
template<class T> struct Row {
  T a[2];
  T *begin() { return a; }
  Last end() { return {a + 2}; }
};
int f(Row<int> &r) {
  int s = 0;
  for (int x : r)
    s += x;
  return s;
}
int main() {
  Row<int> r{{18, 24}};
  return f(r);
}
