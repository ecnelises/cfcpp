/* cf-test
purpose = "Use a class template through a parameter with a different default."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T = char> struct X {
  T n;
};
template <template <class = int> class C> int f() { return sizeof(C<>) + 38; }
int main() { return f<X>(); }
