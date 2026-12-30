/* cf-test
purpose = "Distinguish a less-than operator from a template argument list."
clauses = ["temp.expl.spec", "over.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator<(int) const { return 1; }
};
template<> int Box<int>::operator<(int) const { return 42; }
int main() {
  Box<int> x;
  return x < 4;
}
