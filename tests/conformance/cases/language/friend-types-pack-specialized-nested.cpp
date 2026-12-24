/* cf-test
purpose = "Expand an elaborated nested friend of each specialization."
clauses = ["class.friend", "temp.variadic", "temp.pre"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct C;
template <class... T> class X {
  friend class C<T>::Nested...;
  int n = 42;
};
template <class T> struct C {
  struct Nested {
    static int get(X<int> x) { return x.n; }
  };
};
int main() { return C<int>::Nested::get({}); }
