/* cf-test
purpose = "An inherited static constant precedes a same-named non-type parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct Base { static constexpr int count = 42; };
template<int count> struct Derived : Base {
  int run() { return count; }
};
int main() { Derived<1> d; return d.run(); }
