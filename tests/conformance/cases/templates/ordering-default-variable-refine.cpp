/* cf-test
purpose = "Refine a constrained variable template through concept subsumption."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
concept D = C<T> && sizeof(T) > 1;
template<C T> inline constexpr int result = 0;
template<D U> inline constexpr int result<U> = 42;
int main() { return 42; }
