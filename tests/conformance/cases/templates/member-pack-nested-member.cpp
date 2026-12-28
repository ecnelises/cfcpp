/* cf-test
purpose = "Retain the enclosing class pack across an intervening class template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class V> struct B {
    template<class... W> int eval(W...) {
      return ((sizeof(U) + sizeof(W)) + ... + 30);
    }
  };
};
int main() { return A<int, short>::B<int>{}.eval(short(), 2); }
