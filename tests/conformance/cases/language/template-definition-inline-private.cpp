/* cf-test
purpose = "Retain access to a private inline member after deferred instantiation."
clauses = ["temp.inst","class.access"]
mode = "run"
result = 42
*/
template <class T> class X {
  inline static T n = 42;

public:
  static T f() { return n; }
};
int main() { return X<int>::f(); }
