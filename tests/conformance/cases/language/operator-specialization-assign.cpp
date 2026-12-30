/* cf-test
purpose = "Replace an assignment overload taking an integer."
clauses = ["temp.expl.spec", "over.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator=(int) const { return 1; }
};
template<> int Box<int>::operator=(int) const { return 42; }
int main() {
  Box<int> x;
  return x = 42;
}
