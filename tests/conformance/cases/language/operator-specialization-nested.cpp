/* cf-test
purpose = "Specialize an operator declared two nested classes below a class template."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    struct C {
      int operator()(T) const;
    };
  };
};
template<class T> int A<T>::B::C::operator()(T) const { return 1; }
template<> int A<int>::B::C::operator()(int x) const { return x; }
int main() { return A<int>::B::C{}(42); }
