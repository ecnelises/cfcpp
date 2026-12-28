/* cf-test
purpose = "Deduce and instantiate an empty member pack with an empty class pack."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(Pair<U, V>... p) { return (sizeof(p) + ... + 42); }
};
int main() { return Left<>{}.f(); }
