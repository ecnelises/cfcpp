/* cf-test
purpose = "Find an inherited member before a namespace class template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct tag {};
struct A {
  int tag(int n) { return n; }
};
struct B : A {
  int f() { return tag(42); }
};
int main() { return B{}.f(); }
