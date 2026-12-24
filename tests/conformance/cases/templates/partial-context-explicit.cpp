/* cf-test
purpose = "A parameter used only in a non-deduced context still needs a binding during partial ordering."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct Id {
  using type = T;
};
template <class T> int pick(T) { return 1; }
template <class T> int pick(typename Id<T>::type) { return 42; }
int main() { return pick<int>(3); }
