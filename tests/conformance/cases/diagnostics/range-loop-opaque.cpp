/* cf-test
purpose = "Reject an undefined class specialization even if matching free functions are declared."
clauses = ["stmt.ranged", "temp.inst"]
mode = "diagnose"
code = "E.type.incomplete"
*/
template<class T> struct Row;
extern Row<int> &r;
int *begin(Row<int> &);
int *end(Row<int> &);
int main() {
  int s = 0;
  for (int x : r) // cf-fail
    s += x;
  return s;
}
