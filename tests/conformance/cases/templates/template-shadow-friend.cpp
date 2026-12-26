/* cf-test
purpose = "A friend declaration introduces no member binding for its function name."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  friend void T();
  T value;
};
int main() { return Box<int>{42}.value; }
