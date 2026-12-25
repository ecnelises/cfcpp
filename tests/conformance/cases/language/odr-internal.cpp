/* cf-test
purpose = "Separate internal definitions may use different token sequences and different object layouts."
clauses = ["basic.def.odr", "basic.scope"]
mode = "run"
result = 42
units = ["units/odr-internal.cc"]
*/
namespace { struct Item { int value = 2; int pad; }; }
static inline int read() { return Item{}.value; }
int peer();
int main() { return peer() + read(); }
