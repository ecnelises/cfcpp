/* cf-test
purpose = "Form a variable template with a concept parameter in its declaration."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept P, P T> constexpr int v = sizeof(T);
static_assert(v<Four, int> == 4);
int main() { return 42; }
