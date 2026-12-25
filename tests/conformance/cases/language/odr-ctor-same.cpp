/* cf-test
purpose = "Implicit constructors in two units can call the same constructor with an omitted argument."
clauses = ["basic.def.odr", "class.default.ctor"]
mode = "run"
result = 42
units = ["units/odr-ctor-same.cc"]
*/
struct Item {
  int value;
  Item(int, int = 1);
};
struct Row { Item item = 20; };
int peer();
int main() { Row r; return r.item.value + peer(); }
