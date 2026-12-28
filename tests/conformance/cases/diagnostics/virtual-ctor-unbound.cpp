/* cf-test
purpose = "Check names in a virtual base initializer even when every call constructs a derived class."
clauses = ["class.mi", "class.base.init", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Root {
  Root(int) {}
};
struct Arm : virtual Root {
  Arm() : Root(unknown()) {} // cf-fail
};
struct Top : Arm {
  Top() : Root(42), Arm() {}
};
int main() { Top t; }
