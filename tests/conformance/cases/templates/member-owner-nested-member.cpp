/* cf-test
purpose = "Match template applications in both parts of a pointer-to-member."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<class T, class U> int choose(Box<T> Box<U>::*) { return 42; }
int main() { return choose(&Box<Box<int>>::value); }
