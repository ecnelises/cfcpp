/* cf-test
purpose = "Accept a global qualified-id with an explicit template prefix in member declarations."
clauses = ["basic.lookup.qual", "temp.names"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
struct Outer {
  ::template A<int> v;
};
int main() { return Outer{}.v.x; }
