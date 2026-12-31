/* cf-test
purpose = "Bind a member type with a fixed class template-id."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<class M> int choose(M Box<int>::*m) { return Box<int>{42}.*m; }
int main() { return choose(&Box<int>::value); }
