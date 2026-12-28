/* cf-test
purpose = "Substitute the pointee type in each class argument before matching the member."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... U> struct Left {
  template<class... V> int f(Pair<const U *, V>... p) {
    return (sizeof(p) + ... + 20);
  }
};
int main() {
  return Left<int, short>{}.f(Pair<const int *, short>{},
                              Pair<const short *, int>{});
}
