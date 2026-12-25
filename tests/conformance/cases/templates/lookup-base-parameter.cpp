/* cf-test
purpose = "A function parameter still hides inherited data members."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct A { static constexpr int i = 1; };
template<class T> struct D : A {
  int run(int i) { return i; }
};
int main() { D<int> d; return d.run(42); }
