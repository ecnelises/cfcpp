/* cf-test
purpose = "An attributed template-id declares the named local."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class U> struct Box {
  U x;
};
template<class T> int f(T arg) {
  [[maybe_unused]] Box<T> v{arg};
  return v.x;
}
int main() { return f(42); }
