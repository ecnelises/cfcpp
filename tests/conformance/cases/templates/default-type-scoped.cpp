/* cf-test
purpose = "Names in omitted alias arguments refer to the declaration found where the default was written."
clauses = ["temp.param", "temp.arg", "temp.alias", "temp.res"]
mode = "run"
result = 42
*/
template<class T> struct Binding { T x; };
namespace ns {
  template<class T, class U = Binding<T>> using Pick = U;
  template<class T> struct Binding { int shadow; };
  template<class T> using Use = Pick<T>;
}
int main() {
  ns::Use<int> p{42};
  Binding<int> &original = p;
  return original.x;
}
