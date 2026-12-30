/* cf-test
purpose = "An explicit argument removes the last occurrence from deduction."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
struct V {
  int n;
};
V v{42};
template<class T> int call(T *a, int (*f)(const T *)) { return f(a); }
int main() {
  return call<V>(&v, [](const V *p) { return p->n; });
}
