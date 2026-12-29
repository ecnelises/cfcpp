/* cf-test
purpose = "Renamed parameters can preserve a leading constraint on an unbound primary."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct X {
  template<class T>
    requires(sizeof(T) == 4)
  friend class F;
};
template<class U>
  requires(sizeof(U) == 4)
class F {};
int main() { return 42; }
