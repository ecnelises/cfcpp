/* cf-test
purpose = "Project member aliases and constructor constraints into an alias guide."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T, class U> struct A {
  using type = T;
  int n;
  template <class V>
    requires(sizeof(V) > 1)
  A(type v, U w, V x)
    requires(sizeof(type) == 2)
      : n(v + w + x) {}
};
template <class V> using X = A<V, int>;
int main() {
  X obj(short(20), 11, 11);
  return obj.n;
}
