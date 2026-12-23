/* cf-test
purpose = "A function definition with a by-value argument needs a class layout."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct V {
  T value;
};
int foo(V<int> v) { return v.value; }
int main() { return foo({42}); }
