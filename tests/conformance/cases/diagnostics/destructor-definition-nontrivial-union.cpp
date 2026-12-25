/* cf-test
purpose = "A union constructor callable with no arguments counts even when a constructor argument has a default."
clauses = ["class.dtor", "class.default.ctor"]
mode = "accept"
[cxx26]
mode = "diagnose"
code = "E.dtor.deleted"
*/
template<class T> union Ref {
  Ref(int index = 0) : i(index) {}
  Ref(T value) : value(value) {}
  int i;
  T value;
};
struct Spec { Ref<char *> width; };
void format() {
  Spec spec; // cf-fail
}
