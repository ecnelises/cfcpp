/* cf-test
purpose = "Use the member access context inside an explicit template argument in the leading return type"
clauses = ["class.access", "temp.arg.type"]
mode = "run"
result = 42
*/
template<class T> struct Box { T value; };
class Table {
  using Key = int;
public:
  static Box<Key> get();
};
Box<Table::Key> Table::get() { return {42}; }
int main() { return Table::get().value; }
