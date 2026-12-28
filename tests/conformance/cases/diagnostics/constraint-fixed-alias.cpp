/* cf-test
purpose = "A mapped alias with a different converted value cannot establish subsumption."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, int> struct Tag {};
template<class T> using Sized = Tag<T, sizeof(T)>;
template<class T>
concept Good = sizeof(T) > 0;
template<class T>
  requires Good<Tag<int, 5>>
int choose(T) {
  return 1;
}
template<class T>
  requires(Good<Sized<int>> && true)
int choose(T) {
  return 42;
}
int main() {
  return choose(0); // cf-fail
}
