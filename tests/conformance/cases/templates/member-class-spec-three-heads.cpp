/* cf-test
purpose = "Specialize a three-level nested member class template and shorten the head list after an explicitly specialized enclosing class."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct A {
  template <class U> struct B {
    template <class V> struct C {
      static constexpr int value = 1;
    };
  };
};
template <> template <> struct A<int>::B<long> {
  template <class V> struct C {
    static constexpr int value = 2;
  };
};
template <> struct A<int>::B<long>::C<short> {
  static constexpr int value = 20;
};
template <> template <> template <> struct A<long>::B<int>::C<char> {
  static constexpr int value = 19;
};
int main() {
  return A<int>::B<long>::C<short>::value + A<long>::B<int>::C<char>::value +
         A<int>::B<long>::C<int>::value + A<int>::B<int>::C<int>::value;
}
