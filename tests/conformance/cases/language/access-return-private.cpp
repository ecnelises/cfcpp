/* cf-test
purpose = "A leading return type and a static definition can name a private nested member of their class"
clauses = ["class.access"]
mode = "run"
result = 42
*/
class Data {
  struct Value { int n; };
  static Value defaults;
public:
  Value get();
};
Data::Value Data::defaults{42};
Data::Value Data::get() { return defaults; }
int main() { return Data{}.get().n; }
