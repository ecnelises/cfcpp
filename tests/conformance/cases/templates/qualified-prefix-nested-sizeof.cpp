/* cf-test
purpose = "Accept an explicit template prefix after a class specialization inside sizeof."
clauses = ["temp.names", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S {
  template<class> struct A {
    template<class> struct Inner {
      int x = 42;
    };
  };
};
int main() {
  return sizeof(S::template A<int>::template Inner<long>) == sizeof(int) ? 42
                                                                         : 1;
}
