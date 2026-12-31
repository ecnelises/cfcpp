/* cf-test
purpose = "Read through a pointer to a member of a deduced class specialization."
clauses = ["temp.deduct.type", "expr.mptr.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
Box<int> b{42};
template<class T> int choose(int Box<T>::*m) { return b.*m; }
int main() { return choose(&Box<int>::value); }
