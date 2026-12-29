/* cf-test
purpose = "Propagate overloads through recursively specialized variadic bases."
clauses = ["temp.inst", "namespace.udecl"]
mode = "run"
result = 42
*/
template<class... T> struct Node;
template<> struct Node<> {
  int n;
};
template<class T, class... Rest> struct Node<T, Rest...> : Node<Rest...> {
  using Base = Node<Rest...>;
  using Base::operator=;
  void operator=(T t) { this->n = *t; }
};
int main() {
  Node<int *, short *> v;
  int x = 19;
  short y = 23;
  v = &x;
  int a = v.n;
  v = &y;
  return a + v.n;
}
