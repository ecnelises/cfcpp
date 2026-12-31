/* cf-test
purpose = "Repeating a predicate at a different source location cannot establish subsumption."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
  requires(sizeof(T) > 1)
inline constexpr int result = 0;
template<class U> // cf-fail
  requires(sizeof(U) > 1)
inline constexpr int result<U> = 42;
int main() { return 42; }
