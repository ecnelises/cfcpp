/* cf-test
purpose = "Specialize a private member in its class context."
clauses = ["temp.expl.spec", "class.access"]
mode = "run"
result = 42
*/
template<class T> class O {
  int f() { return 1; }

public:
  int g() { return f(); }
};
using X = O<int>;
template<> int X::f() { return 42; }
int main() { return X{}.g(); }
