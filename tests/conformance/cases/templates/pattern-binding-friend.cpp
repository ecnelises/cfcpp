/* cf-test
purpose = "Defer private type access until the instantiating class has its specialized friendship."
clauses = ["class.friend", "temp.friend", "temp.res"]
mode = "run"
result = 42
*/
template<class> struct Client;
class Model {
  friend struct Client<int>;
  using Key = int;
};
template<class T> struct Client {
  using Value = Model::Key;
  static Value read() { return 42; }
};
int main() { return Client<int>::read(); }
