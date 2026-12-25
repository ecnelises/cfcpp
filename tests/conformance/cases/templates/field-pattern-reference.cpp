/* cf-test
purpose = "Collapse a reference field and preserve its referent when copying an aggregate specialization."
clauses = ["temp.inst", "dcl.ref", "class.copy.ctor"]
mode = "run"
result = 42
*/
template<class T> struct Access { T &&value; };
int main() {
  int number = 40;
  Access<int&> first{number};
  auto second = first;
  second.value += 2;
  return first.value;
}
