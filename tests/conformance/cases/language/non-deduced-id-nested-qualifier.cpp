/* cf-test
purpose = "Substitution can select a type through a class template specialization."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<class V> struct Key {
  using type = V;
};
template<class T> int f(T, Box<typename Key<T>::type> *p) { return 42; }
int main() { return f(2, nullptr); }
