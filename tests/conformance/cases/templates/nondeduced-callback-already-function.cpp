/* cf-test
purpose = "Accept a matching function after function-to-pointer adjustment."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Id {
  using type = T;
};
struct V {
  int n;
};
V v{42};
template<class T> int call(T *a, int (*f)(const typename Id<T>::type *)) {
  return f(a);
}
int get(const V *p) { return p->n; }
int main() { return call(&v, get); }
