/* cf-test
purpose = "Satisfaction sees the arity of each independently deduced pack"
clauses = ["temp.deduct.call","temp.variadic","temp.constr.decl"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct L {};
template <class... A, class... B>
  requires(sizeof...(A) < sizeof...(B))
int f(L<A...>, L<B...>) {
  return 42;
}
int main() { return f(L<>{}, L<int>{}); }
