/* cf-test
purpose = "Preserve the identity of a graph type in an unnamed namespace."
clauses = ["temp.spec", "temp.inst"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct Trait {
  using R = typename T::bad;
};
template<class T> typename Trait<T>::R nodes(const T &v) {
  return Trait<T>::read(v);
}
} // namespace N
using namespace N;
namespace {
template<class D, class T> struct Graph {
  int n = 42;
  int print() const;
  friend struct Trait<const Graph<D, T> *>;
  friend int show(const Graph &g) { return g.print(); }
};
} // namespace
struct Derived : Graph<Derived, int> {
  int get() const { return show(*this); }
};
template<class D, class T> int Graph<D, T>::print() const {
  using Ref = const Graph<D, T> *;
  return nodes<Ref>(this);
}
template<class D, class T> struct Trait<const Graph<D, T> *> {
  using R = int;
  static int read(const Graph<D, T> *p) { return p->n; }
};
int main() { return Derived{}.get(); }
