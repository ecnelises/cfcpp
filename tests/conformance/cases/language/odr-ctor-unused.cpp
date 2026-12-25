/* cf-test
purpose = "A class specialization can remain complete without instantiating its default member initializer."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "run"
result = 42
units = ["units/odr-ctor-unused.cc"]
*/
struct Item { Item(int, int); Item(int, int, int); };
template<class T> class D { T x = 0; };
int peer();
int main() { return sizeof(D<Item>) ? peer() + 21 : 0; }
