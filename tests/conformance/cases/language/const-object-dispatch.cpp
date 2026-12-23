/* cf-test
purpose = "Allow finalization of a const object with a polymorphic base."
clauses = ["class.dtor","class.cdtor"]
mode = "run"
result = 42
*/
struct Base {
  virtual ~Base() {}
};
struct Item : Base {};
const Item x{};
int main() { return 42; }
