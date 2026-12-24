/* cf-test
purpose = "Expand nested and direct friends from different partial specialization packs."
clauses = ["class.friend", "temp.variadic", "temp.spec.partial"]
mode = "run"
result = 42
years = [26]
*/
template <class...> class X;
template <class... T, class... U> class X<X<T...>, X<U...>> {
  friend T::Nested..., U...;
  int n = 21;
};
struct A {
  struct Nested;
};
struct B;
using Y = X<X<A>, X<B, int>>;
struct A::Nested {
  static int get(Y x) { return x.n; }
};
struct B {
  static int get(Y x) { return x.n; }
};
int main() { return A::Nested::get({}) + B::get({}); }
