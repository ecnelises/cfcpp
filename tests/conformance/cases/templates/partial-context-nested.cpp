/* cf-test
purpose = "Preserve a qualified alias as a non-deduced component nested in a template-id."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct Box {};
template <class T> struct Id {
  using type = T;
};
template <class T> int score(T, Box<T>) { return 42; }
template <class T> int score(T, Box<typename Id<T>::type>) { return 1; }
int main() { return score(0, Box<int>{}); }
