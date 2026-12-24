/* cf-test
purpose = "Use the injected class name as an argument from inside its own specialization."
clauses = ["temp.arg.template", "temp.local"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <template <class> class A> struct Wrapper {
  int n = 42;
};
template <class T> struct X {
  Wrapper<X> w;
};
int main() { return X<int>{}.w.n; }
