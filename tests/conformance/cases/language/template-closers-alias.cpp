/* cf-test
purpose = "Close a nested alias template before the following declarator."
clauses = ["temp.names","temp.alias"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  using type = T;
};
template <class T> using Value = typename Box<T>::type;
int main() {
  Value<Value<int>> v = 42;
  return v;
}
