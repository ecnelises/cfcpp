/* cf-test
purpose = "Choose each trailing constraint in its own environment."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U>
  friend int f(U)
    requires(sizeof(T) > 1)
  {
    return sizeof(T);
  }
};
int main() { return f(X<int>{}) + f(X<double>{}) + 30; }
