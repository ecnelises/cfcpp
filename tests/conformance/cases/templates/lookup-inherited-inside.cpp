/* cf-test
purpose = "Inherited lookup applies to the declared type of a data member."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
struct A { using X = int; };
template<class X> struct D : A {
  X field;
  int run() { return field; }
};
int main() { D<char> d; d.field = 42; return sizeof(d.field) == sizeof(int) && d.run() == 42 ? 42 : 1; }
