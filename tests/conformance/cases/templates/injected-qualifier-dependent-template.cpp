/* cf-test
purpose = "Use a dependent specialization followed by its injected name."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  using Value = T;
  static constexpr T k = 42;
  template<int I> static int f() { return I; }
};
template<class T> int f() { return Box<T>::Box::k; }
int main() { return f<int>(); }
