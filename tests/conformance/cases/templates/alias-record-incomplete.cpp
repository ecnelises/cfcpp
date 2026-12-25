/* cf-test
purpose = "Applying a pointer alias does not require the class to be complete."
clauses = ["temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Pending;
template<class T> using Ptr = Pending<T> *;
template<class T> using Slot = Ptr<T> const;
int main() {
  Slot<void> p = nullptr;
  return p ? 0 : 42;
}
