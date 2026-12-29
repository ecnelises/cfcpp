/* cf-test
purpose = "A friend declaration of the enclosing primary cannot omit its constraint."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T>
concept Good = sizeof(T) > 1;
template<class T>
  requires Good<T>
class Box {
  template<class U> friend class Box; // cf-fail
};
int main() { return sizeof(Box<int>) ? 42 : 1; }
