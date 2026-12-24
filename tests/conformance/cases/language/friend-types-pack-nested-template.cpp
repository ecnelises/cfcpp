/* cf-test
purpose = "Expand dependent nested class template specializations."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend class T::template Read<int>...;
  int n = 42;
};
struct A {
  template <class U> struct Read {
    static int get(X<A> x) { return x.n; }
  };
};
int main() { return A::Read<int>::get({}); }
