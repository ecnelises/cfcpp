/* cf-test
purpose = "Deduce a pack of values with fixed class types."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, int V> struct Type {};
template<class... A> struct S {
  template<int... V> int f(Type<A, V>...) { return (V + ... + 0); }
};
int main() { return S<int, short>{}.f(Type<int, 13>{}, Type<short, 29>{}); }
