/* cf-test
purpose = "A pointer to an alias of a non-throwing function preserves the exception specification."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<class T> using F = void() noexcept(sizeof(T));
int main() {
  F<char> *p = nullptr;
  return noexcept(p()) ? 42 : 1;
}
