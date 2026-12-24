/* cf-test
purpose = "Discard an invalid dependent call in an alias used as a trailing return type."
clauses = ["temp.deduct", "over.match"]
mode = "run"
result = 42
*/
struct A {
  static int sample() { return 40; }
};
struct B {};
template <class T> using R = decltype(T::sample());
template <class T> auto get(T) -> R<T> { return T::sample(); }
int get(...) { return 2; }
int main() { return get(B{}) + get(A{}); }
