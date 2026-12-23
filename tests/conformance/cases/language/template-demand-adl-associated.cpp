/* cf-test
purpose = "Argument-dependent lookup includes classes associated through template arguments."
clauses = ["temp.inst","basic.lookup.argdep"]
mode = "run"
result = 42
*/
template <class T> struct Box {};
namespace n {
template <class T> struct A {
  friend int read(Box<A>) { return 42; }
};
} // namespace n
int main() { return read(Box<n::A<int>>{}); }
