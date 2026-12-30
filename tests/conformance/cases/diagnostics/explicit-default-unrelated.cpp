/* cf-test
purpose = "Check other eligible member bodies during explicit class instantiation."
clauses = ["temp.explicit", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct X {
  X() = default;
  T get() { return T::bad; } // cf-fail
};
template struct X<int>;
int main() { return 42; }
