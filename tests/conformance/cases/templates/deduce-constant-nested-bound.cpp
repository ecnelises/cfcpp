/* cf-test
purpose = "Prefer the type from a nested template argument to the implied array bound type in either order."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<int V> struct A {};
template<class T, T N> int use(A<N>, int (&)[N]) { return N; }
template<class T, T N> int rev(int (&)[N], A<N>) { return N; }
int main() {
  int a[21]{};
  return use(A<21>{}, a) + rev(a, A<21>{});
}
