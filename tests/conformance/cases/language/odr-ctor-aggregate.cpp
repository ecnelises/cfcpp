/* cf-test
purpose = "Unrelated explicit aggregate initializers can select distinct constructors."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "run"
result = 42
units = ["units/odr-ctor-aggregate.cc"]
*/
struct B {
  int value;
  B(int) : value(20) {}
  B(long) : value(22) {}
};
struct D { B b; };
int peer();
int main() { D d{1L}; return peer() + d.b.value; }
