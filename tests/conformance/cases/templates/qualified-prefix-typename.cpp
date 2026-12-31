/* cf-test
purpose = "Allow both typename and template on a known class template specialization."
clauses = ["temp.names", "temp.res"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() {
  typename S::template A<int> v;
  return v.x;
}
