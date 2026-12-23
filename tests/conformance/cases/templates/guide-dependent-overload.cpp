/* cf-test
purpose = "Retain a valid explicit guide alongside a failed dependent guide."
clauses = ["over.match.class.deduct","temp.deduct"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  int v;
  S(T x, int y) : v(x + y) {}
};
template <class T> S(T, typename T::type) -> S<T>;
template <class T> S(T, T) -> S<T>;
int main() {
  S x(20, 22);
  return x.v;
}
