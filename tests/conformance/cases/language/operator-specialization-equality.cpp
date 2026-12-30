/* cf-test
purpose = "Apply an explicitly specialized equality operator."
clauses = ["temp.expl.spec", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  bool operator==(int) const { return false; }
};
template<> bool Box<int>::operator==(int) const { return true; }
int main() {
  Box<int> x;
  return (x == 3) ? 42 : 0;
}
