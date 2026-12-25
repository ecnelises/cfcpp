/* cf-test
purpose = "Distinct class template specializations can select different constructors."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "run"
result = 42
units = ["units/odr-ctor-distinct.cc"]
*/
struct B {
  int value;
  B(int) : value(20) {}
  B(long) : value(22) {}
};
template<class T> struct D { B b = T{}; };
int peer();
int main() { D<long> d; return peer() + d.b.value; }
