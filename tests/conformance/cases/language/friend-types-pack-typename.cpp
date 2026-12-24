/* cf-test
purpose = "Keep the typename specifier in each expansion."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... Ts> class X {
  friend typename Ts::Reader...;
  int n = 42;
};
struct A {
  struct Reader {
    static int get(X<A> x) { return x.n; }
  };
};
int main() { return A::Reader::get({}); }
