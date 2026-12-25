/* cf-test
purpose = "Ambiguity between fixed bases cannot fall back to the class template parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct A { using T = char; };
struct B { using T = int; };
template<class T> struct D : A, B {
  int run() { T value = 42; return value; } // cf-fail
};
int main() { D<int> d; return d.run(); }
