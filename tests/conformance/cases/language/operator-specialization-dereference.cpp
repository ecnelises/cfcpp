/* cf-test
purpose = "Specialize an ordinary unary operator of a class template."
clauses = ["temp.expl.spec", "over.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator*() const { return 1; }
};
template<> int Box<int>::operator*() const { return 42; }
int main() {
  Box<int> x;
  return *x;
}
