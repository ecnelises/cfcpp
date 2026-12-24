/* cf-test
purpose = "Keep extra defaults of the original template during instantiation."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T, class U = T> struct X {
  U n;
};
template <template <class> class V> int f() { return sizeof(V<int>) + 38; }
int main() { return f<X>(); }
