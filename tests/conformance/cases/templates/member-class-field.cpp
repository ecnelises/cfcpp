/* cf-test
purpose = "A by-value data member forces the definition of its nested class."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B { T x; } value;
};
int main() { A<int> a{{42}}; return a.value.x; }
