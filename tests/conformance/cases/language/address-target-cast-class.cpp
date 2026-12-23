/* cf-test
purpose = "Resolve the class template return type in a cast to a function pointer."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> struct Item {
  T n;
};
template <class T> Item<T> f() { return {42}; }
int main() {
  auto p = static_cast<Item<int> (*)()>(f);
  return p().n;
}
