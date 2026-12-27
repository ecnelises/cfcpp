/* cf-test
purpose = "Different packing limits can produce identical complete class layouts."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "run"
result = 42
units = ["units/odr-layout-same.cc"]
*/
struct Item { char tag; int value; };
int get(const Item &);
int main() { return get({1, 42}); }
