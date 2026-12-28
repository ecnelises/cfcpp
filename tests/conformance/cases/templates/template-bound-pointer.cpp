/* cf-test
purpose = "Retain pointee qualification when substituting the enclosing type through an alias."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class X, template <X *> class F> struct Use {
  int get() { return F<nullptr>::value; }
};
template <class T> using Token = const T;
template <const int *> struct N {
  static constexpr int value = 42;
};
int main() { return Use<Token<int>, N>{}.get(); }
