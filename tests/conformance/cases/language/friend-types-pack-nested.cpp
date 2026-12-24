/* cf-test
purpose = "Expand qualified nested types found through type parameters."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... Ts> class X {
  friend Ts::Reader...;
  int n = 42;
};
struct A {
  struct Reader {
    static int get(X<A> x) { return x.n; }
  };
};
int main() { return A::Reader::get({}); }
